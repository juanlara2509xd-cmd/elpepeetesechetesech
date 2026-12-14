#pragma once
// Identidad visual de Eclipse: paleta, temas, estilo de ImGui y colores
// compartidos (flow / RGB) para HUD y modulos visuales. Ningun otro archivo
// define colores de interfaz: todo pasa por EclipseGetPalette().

#include <cmath>

struct EclipsePalette {
	ImVec4 bg;
	ImVec4 panel;
	ImVec4 border;
	ImVec4 text;
	ImVec4 muted;
	ImVec4 accent;
	ImVec4 secondary;
	ImVec4 hover;
	ImVec4 off;
	bool light;
};

static inline ImVec4 EclipseRgb(int r, int g, int b, int a = 255) {
	return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

static inline ImVec4 EclipseRgb(const float* c, float a = 1.0f) {
	return ImVec4(c[0], c[1], c[2], a);
}

static inline ImVec4 EclipseAlpha(ImVec4 c, float a) {
	c.w = a;
	return c;
}

static inline ImVec4 EclipseMix(const ImVec4& a, const ImVec4& b, float t) {
	return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

static inline ImU32 EclipseU32(const ImVec4& c) {
	return ImGui::ColorConvertFloat4ToU32(c);
}

// Colores fijos de estado (lista de jugadores, errores, vida en el ESP).
// Ninguno es blanco o negro puro.
namespace EclipseState {
	static const ImVec4 Danger   = EclipseRgb(244, 96, 128);
	static const ImVec4 Friend   = EclipseRgb(125, 211, 252);
	static const ImVec4 Bot      = EclipseRgb(252, 211, 77);
	static const ImVec4 Healthy  = EclipseRgb(110, 231, 160);
	static const ImVec4 Warning  = EclipseRgb(251, 191, 36);
	static const ImVec4 Shadow   = EclipseRgb(10, 6, 16);
}

struct EclipseAccentPreset {
	int r, g, b;
};

// Nombres en la tabla de idioma (S_AccentViolet .. S_AccentCoral), mismo orden.
static const EclipseAccentPreset kAccentPresets[] = {
	{168, 85, 247},   // violeta Eclipse
	{236, 72, 153},   // rosa
	{140, 110, 255},  // lavanda
	{34, 211, 238},   // cian
	{52, 211, 153},   // menta
	{251, 191, 36},   // ambar
	{251, 113, 133},  // coral
};

EclipsePalette EclipseGetPalette() {
	EclipsePalette p;
	p.light = false;
	switch (uiTheme) {
		case 1: // Oscuro: neutro, sin tinte violeta en las superficies
			p.bg        = EclipseRgb(16, 16, 22);
			p.panel     = EclipseRgb(30, 30, 38);
			p.border    = EclipseRgb(66, 66, 82);
			p.text      = EclipseRgb(236, 236, 244);
			p.muted     = EclipseRgb(156, 156, 174);
			p.secondary = EclipseRgb(249, 168, 212);
			p.off       = EclipseRgb(52, 52, 64);
			break;
		case 2: // Claro: lavanda clara, nunca blanco puro
			p.bg        = EclipseRgb(244, 240, 250);
			p.panel     = EclipseRgb(230, 222, 244);
			p.border    = EclipseRgb(184, 160, 224);
			p.text      = EclipseRgb(36, 22, 58);
			p.muted     = EclipseRgb(104, 84, 136);
			p.secondary = EclipseRgb(214, 100, 164);
			p.off       = EclipseRgb(206, 194, 228);
			p.light     = true;
			break;
		case 3: // Manual
			p.bg        = EclipseRgb(uiManualBg);
			p.panel     = EclipseRgb(uiManualPanel);
			p.border    = EclipseRgb(uiManualBorder);
			p.text      = EclipseRgb(uiManualText);
			p.muted     = EclipseRgb(uiManualMuted);
			p.secondary = EclipseRgb(uiManualSecondary);
			p.off       = EclipseRgb(uiManualOff);
			p.light     = (uiManualBg[0] + uiManualBg[1] + uiManualBg[2]) > 1.8f;
			break;
		default: // Eclipse (v5): paleta azul de referencia (captura del menu)
			p.bg        = EclipseRgb(0, 0, 0);
			p.panel     = EclipseRgb(39, 42, 51);
			p.border    = EclipseRgb(73, 105, 161);
			p.text      = EclipseRgb(213, 215, 221);
			p.muted     = EclipseRgb(170, 173, 179);
			p.secondary = EclipseRgb(168, 183, 212);
			p.off       = EclipseRgb(36, 39, 48);
			break;
	}
	p.accent = EclipseRgb(uiAccent);
	p.hover = EclipseAlpha(p.accent, 120 / 255.0f);
	return p;
}

// ---------------------------------------------------------------------------
// Tiempo de animacion. Con las animaciones apagadas se congela, asi el flow,
// los puntos del fondo y las transiciones quedan quietos.
// ---------------------------------------------------------------------------
float EclipseAnimTime() {
	static float accumulated = 0.0f;
	static int lastFrame = -1;
	int frame = ImGui::GetFrameCount();
	if (frame != lastFrame) {
		lastFrame = frame;
		if (uiAnimations) accumulated += ImGui::GetIO().DeltaTime * uiAnimSpeed;
	}
	return accumulated;
}

// Progreso 0..1 de una transicion que empezo en `start` (tiempo de ImGui).
float EclipseTransition(double start, float duration = 0.22f) {
	if (!uiAnimations) return 1.0f;
	float t = (float)(ImGui::GetTime() - start) / (duration / ImMax(uiAnimSpeed, 0.05f));
	t = ImSaturate(t);
	return 1.0f - (1.0f - t) * (1.0f - t);
}

// ---------------------------------------------------------------------------
// Paleta compartida: flow (A -> B -> A desplazandose) o RGB. La usan el
// watermark, la lista de modulos, el ESP, los tracers y los numeros de dano.
// ---------------------------------------------------------------------------
static float EclipseFlowLength() {
	return 260.0f * ImMax(scaleGlobal, 0.25f);
}

ImVec4 EclipseFlowAt(float x, float y, float alpha = 1.0f) {
	float phase = (x + y * 0.35f) / EclipseFlowLength() + EclipseAnimTime() * flowSpeed * 0.35f;
	float t = fmodf(phase, 2.0f);
	if (t < 0.0f) t += 2.0f;
	if (t > 1.0f) t = 2.0f - t;
	t = t * t * (3.0f - 2.0f * t);
	return EclipseAlpha(EclipseMix(EclipseRgb(flowColorA), EclipseRgb(flowColorB), t), alpha);
}

ImVec4 EclipseRainbowAt(float x, float y, float alpha = 1.0f) {
	float hue = fmodf(EclipseAnimTime() * 0.12f * flowSpeed + (x + y * 0.35f) / (EclipseFlowLength() * 4.0f), 1.0f);
	if (hue < 0.0f) hue += 1.0f;
	ImVec4 c(0, 0, 0, alpha);
	ImGui::ColorConvertHSVtoRGB(hue, 0.62f, 1.0f, c.x, c.y, c.z);
	return c;
}

// Color de la paleta compartida en un punto de la pantalla.
ImVec4 EclipseVisualColor(ImVec2 pos, float alpha = 1.0f) {
	switch (visualColorMode) {
		case 1: return EclipseFlowAt(pos.x, pos.y, alpha);
		case 2: return EclipseRainbowAt(pos.x, pos.y, alpha);
		default: return EclipseAlpha(EclipseRgb(uiAccent), alpha);
	}
}

// Recolorea los vertices [start, end) segun su posicion, conservando el alpha
// de cada vertice. Sirve para texto y rectangulos con degradado vivo.
void EclipseShadeVerts(ImDrawList* draw_list, int start, int end, bool usePalette) {
	ImDrawVert* verts = draw_list->VtxBuffer.Data;
	for (int i = start; i < end; i++) {
		ImDrawVert& v = verts[i];
		float alpha = ((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;
		ImVec4 c = usePalette ? EclipseVisualColor(v.pos, alpha) : EclipseFlowAt(v.pos.x, v.pos.y, alpha);
		v.col = EclipseU32(c);
	}
}

// Texto con el degradado de marca (siempre flow, independiente del modo de la
// paleta de modulos). `shadow` dibuja una sombra suave debajo.
void EclipseFlowText(ImDrawList* draw_list, ImVec2 pos, const char* text, float fontSize, float alpha = 1.0f, bool shadow = true) {
	if (shadow) {
		ImVec4 s = EclipseAlpha(EclipseState::Shadow, 0.55f * alpha);
		draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1.5f, pos.y + 1.5f), EclipseU32(s), text);
	}
	int start = draw_list->VtxBuffer.Size;
	draw_list->AddText(nullptr, fontSize, pos, EclipseU32(ImVec4(1, 1, 1, alpha)), text);
	EclipseShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, false);
}

// v6: logo "eclipse" en color solido (#006175, captura del menu). Misma sombra que EclipseFlowText.
void EclipseBrandText(ImDrawList* draw_list, ImVec2 pos, const char* text, float fontSize, float alpha = 1.0f, bool shadow = true) {
	if (shadow) {
		ImVec4 s = EclipseAlpha(EclipseState::Shadow, 0.55f * alpha);
		draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1.5f, pos.y + 1.5f), EclipseU32(s), text);
	}
	draw_list->AddText(nullptr, fontSize, pos, EclipseU32(ImVec4(0.0f, 97.0f / 255.0f, 117.0f / 255.0f, alpha)), text);
}

// Linea con degradado entre dos colores: ImGui solo pinta lineas de un color,
// asi que se parte en tramos.
void EclipseGradientLine(ImDrawList* draw_list, ImVec2 a, ImVec2 b, ImVec4 colA, ImVec4 colB, float thickness, int segments = 12) {
	for (int i = 0; i < segments; i++) {
		float t0 = (float)i / segments;
		float t1 = (float)(i + 1) / segments;
		ImVec2 p0(a.x + (b.x - a.x) * t0, a.y + (b.y - a.y) * t0);
		ImVec2 p1(a.x + (b.x - a.x) * t1, a.y + (b.y - a.y) * t1);
		draw_list->AddLine(p0, p1, EclipseU32(EclipseMix(colA, colB, (t0 + t1) * 0.5f)), thickness);
	}
}

// Panel de vidrio rectangular: fondo translucido, borde y filo de acento.
void EclipseGlassPanel(ImDrawList* draw_list, ImVec2 min, ImVec2 max, float alpha = 1.0f, bool accentEdge = true) {
	EclipsePalette p = EclipseGetPalette();
	draw_list->AddRectFilled(min, max, EclipseU32(EclipseAlpha(p.bg, uiGlassOpacity * 0.85f * alpha)));
	draw_list->AddRect(min, max, EclipseU32(EclipseAlpha(p.border, 0.75f * alpha)), 0.0f, 0, 1.0f);
	if (accentEdge) {
		int start = draw_list->VtxBuffer.Size;
		draw_list->AddRectFilled(min, ImVec2(max.x, min.y + 2.0f * ImMax(scaleGlobal, 0.5f)), EclipseU32(ImVec4(1, 1, 1, alpha)));
		EclipseShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, false);
	}
}

// ---------------------------------------------------------------------------
// Estilo de ImGui. El tamano base se fija una vez (escala de pantalla) y la
// escala del menu se aplica encima cuando cambia.
// ---------------------------------------------------------------------------
static ImGuiStyle g_baseStyle;
static bool g_baseStyleReady = false;
static float g_appliedScale = -1.0f;

void EclipseInitStyle() {
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowPadding    = ImVec2(8.0f, 8.0f);
	style.FramePadding     = ImVec2(5.0f, 2.0f);
	style.CellPadding      = ImVec2(6.0f, 6.0f);
	style.ItemSpacing      = ImVec2(6.0f, 6.0f);
	style.ItemInnerSpacing = ImVec2(6.0f, 6.0f);
	style.IndentSpacing    = 25.0f;
	style.ScrollbarSize    = 10.0f;
	style.GrabMinSize      = 10.0f;
	style.TabBarBorderSize = 0.0f;
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
	style.ButtonTextAlign  = ImVec2(0.5f, 0.5f);
	style.WindowRounding = style.ChildRounding = style.FrameRounding = 0.0f;
	style.PopupRounding = style.ScrollbarRounding = style.GrabRounding = style.TabRounding = 0.0f;
	style.HoverDelayShort = 0.35f;
}

// Llamar despues de escalar el estilo a la pantalla (resize).
void EclipseCaptureBaseStyle() {
	g_baseStyle = ImGui::GetStyle();
	g_baseStyleReady = true;
	g_appliedScale = -1.0f;
}

void EclipseApplyTheme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImGuiIO& io = ImGui::GetIO();

	if (g_baseStyleReady && uiScale != g_appliedScale) {
		style = g_baseStyle;
		style.ScaleAllSizes(uiScale);
		float border = ImMax(1.0f, scaleGlobal * 1.5f);
		style.WindowBorderSize = style.ChildBorderSize = style.PopupBorderSize = border;
		style.FrameBorderSize = ImMax(1.0f, scaleGlobal);
		style.TabBorderSize = 0.0f;
		io.FontGlobalScale = scaleGlobal * uiScale;
		g_appliedScale = uiScale;
	}

	EclipsePalette p = EclipseGetPalette();
	float glass = ImClamp(uiGlassOpacity, 0.2f, 1.0f);
	ImVec4* c = style.Colors;

	c[ImGuiCol_Text]                  = p.text;
	c[ImGuiCol_TextDisabled]          = EclipseAlpha(p.muted, 0.7f);
	c[ImGuiCol_WindowBg]              = EclipseAlpha(p.bg, glass);
	c[ImGuiCol_ChildBg]               = EclipseAlpha(p.panel, glass * 0.25f);
	c[ImGuiCol_PopupBg]               = EclipseAlpha(p.panel, 0.97f);
	c[ImGuiCol_Border]                = EclipseAlpha(p.border, 0.95f);
	c[ImGuiCol_BorderShadow]          = ImVec4(0, 0, 0, 0);
	ImVec4 frame = EclipseMix(p.panel, p.border, p.light ? 0.15f : 0.22f);
	c[ImGuiCol_FrameBg]               = EclipseAlpha(frame, 0.95f);
	c[ImGuiCol_FrameBgHovered]        = p.hover;
	c[ImGuiCol_FrameBgActive]         = EclipseAlpha(p.accent, 0.55f);
	c[ImGuiCol_TitleBg]               = EclipseAlpha(p.bg, ImMin(1.0f, glass + 0.1f));
	c[ImGuiCol_TitleBgActive]         = EclipseAlpha(p.panel, ImMin(1.0f, glass + 0.1f));
	c[ImGuiCol_TitleBgCollapsed]      = EclipseAlpha(p.bg, glass * 0.6f);
	c[ImGuiCol_MenuBarBg]             = EclipseAlpha(p.panel, glass);
	c[ImGuiCol_ScrollbarBg]           = EclipseAlpha(p.bg, 0.25f);
	c[ImGuiCol_ScrollbarGrab]         = EclipseAlpha(p.off, 0.9f);
	c[ImGuiCol_ScrollbarGrabHovered]  = p.hover;
	c[ImGuiCol_ScrollbarGrabActive]   = p.accent;
	c[ImGuiCol_CheckMark]             = p.accent;
	c[ImGuiCol_SliderGrab]            = p.accent;
	c[ImGuiCol_SliderGrabActive]      = p.secondary;
	c[ImGuiCol_Button]                = EclipseAlpha(frame, 0.95f);
	c[ImGuiCol_ButtonHovered]         = p.hover;
	c[ImGuiCol_ButtonActive]          = EclipseAlpha(p.accent, 0.85f);
	c[ImGuiCol_Header]                = EclipseAlpha(p.accent, 0.35f);
	c[ImGuiCol_HeaderHovered]         = p.hover;
	c[ImGuiCol_HeaderActive]          = EclipseAlpha(p.accent, 0.70f);
	c[ImGuiCol_Separator]             = EclipseAlpha(p.border, 0.9f);
	c[ImGuiCol_SeparatorHovered]      = p.hover;
	c[ImGuiCol_SeparatorActive]       = p.accent;
	c[ImGuiCol_ResizeGrip]            = EclipseAlpha(p.accent, 0.25f);
	c[ImGuiCol_ResizeGripHovered]     = p.hover;
	c[ImGuiCol_ResizeGripActive]      = p.accent;
	c[ImGuiCol_Tab]                   = EclipseAlpha(frame, 0.75f);
	c[ImGuiCol_TabHovered]            = p.hover;
	c[ImGuiCol_TabActive]             = EclipseAlpha(p.accent, 0.80f);
	c[ImGuiCol_TabUnfocused]          = EclipseAlpha(p.panel, 0.45f);
	c[ImGuiCol_TabUnfocusedActive]    = EclipseAlpha(p.accent, 0.55f);
	c[ImGuiCol_PlotLines]             = p.accent;
	c[ImGuiCol_PlotLinesHovered]      = p.secondary;
	c[ImGuiCol_PlotHistogram]         = p.accent;
	c[ImGuiCol_PlotHistogramHovered]  = p.secondary;
	c[ImGuiCol_TableHeaderBg]         = EclipseAlpha(p.panel, 0.9f);
	c[ImGuiCol_TableBorderStrong]     = EclipseAlpha(p.border, 0.9f);
	c[ImGuiCol_TableBorderLight]      = EclipseAlpha(p.border, 0.45f);
	c[ImGuiCol_TableRowBg]            = ImVec4(0, 0, 0, 0);
	c[ImGuiCol_TableRowBgAlt]         = EclipseAlpha(p.panel, 0.25f);
	c[ImGuiCol_TextSelectedBg]        = EclipseAlpha(p.accent, 0.35f);
	c[ImGuiCol_DragDropTarget]        = p.secondary;
	c[ImGuiCol_NavHighlight]          = p.accent;
	c[ImGuiCol_NavWindowingHighlight] = EclipseAlpha(p.accent, 0.7f);
	c[ImGuiCol_NavWindowingDimBg]     = EclipseAlpha(p.bg, 0.4f);
	c[ImGuiCol_ModalWindowDimBg]      = EclipseAlpha(p.bg, 0.55f);
}
