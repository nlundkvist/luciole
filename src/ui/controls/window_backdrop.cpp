#include "ui/controls/window_backdrop.h"

#include "ui/palette.h"
#include "ui/style.h"

#include <algorithm>

WindowBackdrop::WindowBackdrop() {
  setParticipatesInLayout(false);
  setHitTestVisible(false);
  setZIndex(-1);
  setVisible(false);
  m_paletteConn = paletteChanged().connect([this] { apply(); });
  m_radiusConn = Style::cornerRadiusChanged().connect([this] { apply(); });
}

void WindowBackdrop::setFillOpacity(float opacity) {
  m_opacity = opacity;
  apply();
}

void WindowBackdrop::layout(float width, float height, const LayoutRect& content, bool roundCorner) {
  setPosition(0.0F, 0.0F);
  setFrameSize(width, height);
  m_inset = {
      .left = content.x,
      .top = content.y,
      .right = std::max(0.0F, width - content.x - content.width),
      .bottom = std::max(0.0F, height - content.y - content.height),
  };
  m_roundCorner = roundCorner;
  apply();
}

void WindowBackdrop::apply() {
  RoundedRectStyle style;
  style.fill = resolveColorSpec(colorSpecFromRole(ColorRole::SurfaceContainerLow, m_opacity));
  style.logicalInset = m_inset;
  style.radius.tl = m_roundCorner ? Style::scaledRadiusXl() : 0.0F;
  style.invertFill = true;
  setStyle(style);
}
