#pragma once
// Filtros de la imagen de fondo del menu: tono, saturacion, brillo, contraste y
// desenfoque. Trabajan sobre una copia de los pixeles originales. El desenfoque se
// recalcula solo cuando cambia, y el color solo cuando cambia algun ajuste.

struct BgFilterState {
	float hue, saturation, brightness, contrast;
	int blur;
	float bloom, vignette, grain;  // realismo: brillo intenso, viñeta, grano
};

static std::vector<unsigned char> g_bgOrig;     // RGBA original decodificado
static std::vector<unsigned char> g_bgBlurred;  // RGBA con el desenfoque aplicado
static std::vector<unsigned char> g_bgGlow;     // zonas brillantes desenfocadas (bloom)
static std::vector<unsigned char> g_bgWork;     // RGBA final que se sube a la GPU
static BgFilterState g_bgApplied = {0.0f, 1.0f, 1.0f, 1.0f, 0, 0.0f, 0.0f, 0.0f};
static BgFilterState g_bgBlurApplied = {0.0f, 1.0f, 1.0f, 1.0f, -1, 0.0f, 0.0f, 0.0f};
static bool g_bgHasApplied = false;

// Desenfoque de caja separable: horizontal y luego vertical, radio r en pixeles.
static void BgBoxBlur(const std::vector<unsigned char>& src, std::vector<unsigned char>& dst, int w, int h, int r) {
	dst = src;
	if (r <= 0 || w <= 0 || h <= 0) return;
	std::vector<unsigned char> tmp(src.size());
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			int s[4] = {0, 0, 0, 0}, n = 0;
			for (int k = -r; k <= r; k++) {
				int xx = x + k;
				if (xx < 0 || xx >= w) continue;
				const unsigned char* p = &src[((size_t)y * w + xx) * 4];
				for (int c = 0; c < 4; c++) s[c] += p[c];
				n++;
			}
			unsigned char* o = &tmp[((size_t)y * w + x) * 4];
			for (int c = 0; c < 4; c++) o[c] = (unsigned char)(s[c] / n);
		}
	}
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			int s[4] = {0, 0, 0, 0}, n = 0;
			for (int k = -r; k <= r; k++) {
				int yy = y + k;
				if (yy < 0 || yy >= h) continue;
				const unsigned char* p = &tmp[((size_t)yy * w + x) * 4];
				for (int c = 0; c < 4; c++) s[c] += p[c];
				n++;
			}
			unsigned char* o = &dst[((size_t)y * w + x) * 4];
			for (int c = 0; c < 4; c++) o[c] = (unsigned char)(s[c] / n);
		}
	}
}

// Rotacion de tono (matriz de matiz en RGB), angulo en grados.
static void BgHueMatrix(float degrees, float m[3][3]) {
	const float rad = degrees * 3.14159265f / 180.0f;
	const float c = cosf(rad), s = sinf(rad);
	const float k = 0.57735027f;  // 1/sqrt(3)
	const float t = (1.0f - c) / 3.0f;
	m[0][0] = c + t;          m[0][1] = t - k * s;      m[0][2] = t + k * s;
	m[1][0] = t + k * s;      m[1][1] = c + t;          m[1][2] = t - k * s;
	m[2][0] = t - k * s;      m[2][1] = t + k * s;      m[2][2] = c + t;
}

// Zonas brillantes (por encima de un umbral), desenfocadas: halo del bloom.
static void BgMakeGlow(const std::vector<unsigned char>& src, std::vector<unsigned char>& glow, int w, int h) {
	glow.assign(src.size(), 0);
	for (size_t i = 0; i + 3 < src.size(); i += 4) {
		float r = src[i] / 255.0f, g = src[i + 1] / 255.0f, b = src[i + 2] / 255.0f;
		float lum = 0.299f * r + 0.587f * g + 0.114f * b;
		float k = ImClamp((lum - 0.55f) / 0.45f, 0.0f, 1.0f);
		glow[i]     = (unsigned char)(r * k * 255.0f);
		glow[i + 1] = (unsigned char)(g * k * 255.0f);
		glow[i + 2] = (unsigned char)(b * k * 255.0f);
		glow[i + 3] = 255;
	}
	std::vector<unsigned char> tmp;
	BgBoxBlur(glow, tmp, w, h, 8);
	glow.swap(tmp);
}

// Tono, saturacion, brillo, contraste, bloom, viñeta y grano. El grano es fijo
// (no parpadea) para no gastar CPU en cada cuadro.
static void BgColorGrade(const std::vector<unsigned char>& src, const std::vector<unsigned char>& glow,
                         std::vector<unsigned char>& dst, const BgFilterState& st, int w, int h) {
	dst.resize(src.size());
	float m[3][3];
	BgHueMatrix(st.hue, m);
	const float cx = (w - 1) * 0.5f, cy = (h - 1) * 0.5f;
	const float maxd = ImMax(sqrtf(cx * cx + cy * cy), 1.0f);
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			size_t i = ((size_t)y * w + x) * 4;
			float r = src[i] / 255.0f, g = src[i + 1] / 255.0f, b = src[i + 2] / 255.0f;
			// tono
			float nr = m[0][0] * r + m[0][1] * g + m[0][2] * b;
			float ng = m[1][0] * r + m[1][1] * g + m[1][2] * b;
			float nb = m[2][0] * r + m[2][1] * g + m[2][2] * b;
			// saturacion
			float lum = 0.299f * nr + 0.587f * ng + 0.114f * nb;
			nr = lum + (nr - lum) * st.saturation;
			ng = lum + (ng - lum) * st.saturation;
			nb = lum + (nb - lum) * st.saturation;
			// brillo y contraste
			nr = (nr * st.brightness - 0.5f) * st.contrast + 0.5f;
			ng = (ng * st.brightness - 0.5f) * st.contrast + 0.5f;
			nb = (nb * st.brightness - 0.5f) * st.contrast + 0.5f;
			// bloom: luz que irradian las zonas brillantes
			nr += glow[i] / 255.0f * st.bloom;
			ng += glow[i + 1] / 255.0f * st.bloom;
			nb += glow[i + 2] / 255.0f * st.bloom;
			// viñeta: oscurece hacia las esquinas
			float dx = (x - cx) / maxd, dy = (y - cy) / maxd;
			float vig = ImClamp(1.0f - st.vignette * (dx * dx + dy * dy) * 1.5f, 0.0f, 1.0f);
			nr *= vig; ng *= vig; nb *= vig;
			// grano estático (hash determinista por pixel)
			unsigned int hsh = ((unsigned int)x * 73856093u) ^ ((unsigned int)y * 19349663u);
			hsh = (hsh ^ (hsh >> 13)) * 1274126177u;
			float n = ((hsh & 0xFFFFu) / 65535.0f - 0.5f) * st.grain;
			nr += n; ng += n; nb += n;
			dst[i]     = (unsigned char)(ImClamp(nr, 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[i + 1] = (unsigned char)(ImClamp(ng, 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[i + 2] = (unsigned char)(ImClamp(nb, 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[i + 3] = src[i + 3];
		}
	}
}

static bool BgSameState(const BgFilterState& a, const BgFilterState& b) {
	return a.hue == b.hue && a.saturation == b.saturation && a.brightness == b.brightness &&
	       a.contrast == b.contrast && a.blur == b.blur && a.bloom == b.bloom &&
	       a.vignette == b.vignette && a.grain == b.grain;
}

static void BgUploadTexture() {
	if (!g_bgTexture) glGenTextures(1, &g_bgTexture);
	glBindTexture(GL_TEXTURE_2D, g_bgTexture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, g_bgWidth, g_bgHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, g_bgWork.data());
}

// Recalcula la imagen solo si cambio algun ajuste desde la ultima vez.
static void BgFilterUpdate(const BgFilterState& st) {
	if (g_bgOrig.empty()) return;  // la textura se crea en la primera subida
	if (g_bgHasApplied && BgSameState(st, g_bgApplied)) return;
	if (st.blur != g_bgBlurApplied.blur || !g_bgHasApplied) {
		BgBoxBlur(g_bgOrig, g_bgBlurred, g_bgWidth, g_bgHeight, st.blur);
		BgMakeGlow(g_bgBlurred, g_bgGlow, g_bgWidth, g_bgHeight);
		g_bgBlurApplied = st;
	}
	BgColorGrade(g_bgBlurred, g_bgGlow, g_bgWork, st, g_bgWidth, g_bgHeight);
	BgUploadTexture();
	g_bgApplied = st;
	g_bgHasApplied = true;
}
