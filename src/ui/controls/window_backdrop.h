#pragma once

#include "render/scene/rect_node.h"
#include "ui/signal.h"

// The window background while it is translucent. It leaves out the content plane, whose panes fill themselves at the
// same opacity: painting both there would blend the two and make the panes more opaque than the chrome around them.
class WindowBackdrop final : public RectNode {
public:
  WindowBackdrop();

  void setFillOpacity(float opacity);
  // `content` is in this node's coordinates. `roundCorner` matches a pane whose top-left corner is rounded.
  void layout(float width, float height, const LayoutRect& content, bool roundCorner);

private:
  void apply();

  float m_opacity = 1.0F;
  RectInsets m_inset;
  bool m_roundCorner = false;
  Signal<>::ScopedConnection m_paletteConn;
  Signal<>::ScopedConnection m_radiusConn;
};
