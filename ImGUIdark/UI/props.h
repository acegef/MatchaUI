#pragma once
#include "types.h"

namespace ui {
int choice(std::initializer_list<const char*> l, const char* v);
int icon(const char* name);
int asset(const char* file);
void hex(float (&c)[4], const char* v);

template <class T> struct Props {
    T& put(float Element::*m, float v) { return ref(m) = v, self(); }
    T& put(int Element::*m, int v) { return ref(m) = v, self(); }
    T& hue(float (Element::*m)[4], const char* v) { return hex(ref(m), v), self(); }
    template <size_t N> T& str(char (Element::*m)[N], const char* v) { return snprintf(ref(m), N, "%s", v), self(); }

    T& four(float (Element::*m)[4], float a, float b, float c, float d) {
        auto& v = ref(m);
        v[0] = a, v[1] = b, v[2] = c, v[3] = d;
        return self();
    }

    T& radius(float v) { return put(&Element::linked, 1), put(&Element::rounded, v > 0), four(&Element::radius, v, v, v, v); }
    T& radius(float tl, float tr, float br, float bl) { return put(&Element::linked, 0), put(&Element::rounded, 1), four(&Element::radius, tl, tr, br, bl); }
    T& stroke(const char* v, float width = 1) { return hue(&Element::stroke, v), put(&Element::border, width > 0), put(&Element::strokeWidth, width); }
    T& strokeWidth(float v) { return put(&Element::strokeWidth, v); }
    T& border(bool v) { return put(&Element::border, v); }
    T& noStroke() { return put(&Element::border, 0); }
    T& visible(bool v = true) { return put(&Element::visible, v); }
    T& image(const char* file) { return put(&Element::image, asset(file)); }
    T& font(const char* file) { return put(&Element::font, asset(file)); }
    T& opacity(float v) { return put(&Element::opacity, v); }
    T& fill(const char* v) { return hue(&Element::fill, v); }
    T& gradient(const char* v) { return put(&Element::gradient, choice({"off", "linear", "radial", "beam", "smoke"}, v)); }
    T& fill2(const char* v) { return hue(&Element::fill2, v); }
    T& angle(float v) { return put(&Element::angle, v); }
    T& gradientX(float v) { return put(&Element::gradientX, v); }
    T& gradientY(float v) { return put(&Element::gradientY, v); }
    T& gradientSize(float v) { return put(&Element::gradientSize, v); }
    T& squircle(float v) { return put(&Element::squircle, v); }
    T& strokePosition(const char* v) { return put(&Element::strokePosition, choice({"inside", "center", "outside"}, v)); }
    T& shadow(float v) { return put(&Element::shadow, v); }
    T& shadowColor(const char* v) { return hue(&Element::shadowColor, v); }
    T& shadowX(float v) { return put(&Element::shadowX, v); }
    T& shadowY(float v) { return put(&Element::shadowY, v); }
    T& blur(float v) { return put(&Element::blur, v); }
    T& glass(const char* v) { return put(&Element::glass, choice({"off", "blur", "frosted"}, v)); }
    T& glassBlur(float v) { return put(&Element::glassBlur, v); }
    T& glassTint(float v) { return put(&Element::glassTint, v); }
    T& glassGrain(float v) { return put(&Element::glassGrain, v); }
    T& glassSaturation(float v) { return put(&Element::glassSaturation, v); }
    T& imageFit(const char* v) { return put(&Element::imageFit, choice({"cover", "contain", "stretch"}, v)); }
    T& imageOpacity(float v) { return put(&Element::imageOpacity, v); }
    T& imageBlur(float v) { return put(&Element::imageBlur, v); }
    T& icon(const char* v) { return put(&Element::icon, ui::icon(v)); }
    T& fontSize(float v) { return put(&Element::fontSize, v); }
    T& bold(bool v = true) { return put(&Element::bold, v); }
    T& align(const char* v) { return put(&Element::align, choice({"left", "center", "right"}, v)); }
    T& uppercase(bool v = true) { return put(&Element::uppercase, v); }
    T& letterSpacing(float v) { return put(&Element::letterSpacing, v); }
    T& titleSize(float v) { return put(&Element::titleSize, v); }
    T& header(const char* v) { return put(&Element::header, choice({"above", "inside", "none"}, v)); }
    T& titleLine(bool v = true) { return put(&Element::titleLine, v); }
    T& lineGap(float v) { return put(&Element::lineGap, v); }
    T& lineSpace(float v) { return put(&Element::lineSpace, v); }
    T& lineLeft(float v) { return put(&Element::lineLeft, v); }
    T& lineRight(float v) { return put(&Element::lineRight, v); }
    T& lineLength(float v) { return put(&Element::lineLength, v); }
    T& lineThickness(float v) { return put(&Element::lineThickness, v); }
    T& lineAlign(const char* v) { return put(&Element::lineAlign, choice({"left", "center", "right"}, v)); }
    T& linePosition(const char* v) { return put(&Element::linePosition, choice({"below", "beside"}, v)); }
    T& topLine(float v) { return put(&Element::topLine, v); }
    T& padding(float v) { return put(&Element::padding, v); }
    T& gap(float v) { return put(&Element::gap, v); }
    T& pagePadding(float l, float t, float r, float b) { return four(&Element::pagePadding, l, t, r, b); }
    T& columnGap(float v) { return put(&Element::columnGap, v); }
    T& labels(const char* v) { return put(&Element::labels, choice({"both", "icons", "text", "active"}, v)); }
    T& highlight(const char* v) { return put(&Element::highlight, choice({"auto", "soft", "line", "solid", "outline", "none", "top"}, v)); }
    T& itemSize(float v) { return put(&Element::itemSize, v); }
    T& itemPadding(float v) { return put(&Element::itemPadding, v); }
    T& inset(float v) { return put(&Element::inset, v); }
    T& itemRadius(float v) { return put(&Element::itemRadius, v); }
    T& start(float v) { return put(&Element::start, v); }
    T& equal(bool v = true) { return put(&Element::equal, v); }
    T& edgeLine(bool v = true) { return put(&Element::edgeLine, v); }
    T& search(bool v = true) { return put(&Element::search, v); }
    T& min(float v) { return put(&Element::min, v); }
    T& max(float v) { return put(&Element::max, v); }
    T& decimals(int v) { return put(&Element::decimals, v); }
    T& unit(const char* v) { return str(&Element::unit, v); }
    T& oneLine(bool v = true) { return put(&Element::oneLine, v); }
    T& hint(const char* v) { return str(&Element::hint, v); }
    T& gear(bool v = true) { return put(&Element::gear, v); }
    T& popup(bool v = true) { return put(&Element::popup, v); }
    T& alwaysShow(bool v = true) { return put(&Element::alwaysShow, v); }
    T& duration(float v) { return put(&Element::duration, v); }
    T& rotation(float v) { return put(&Element::rotation, v); }
    T& iconRotation(float v) { return put(&Element::iconRotation, v); }
    T& iconSize(float v) { return put(&Element::iconSize, v); }
    T& tint(const char* v) { return hue(&Element::tint, v); }
    T& shine(float v) { return put(&Element::shine, v); }
    T& shineGlow(float v) { return put(&Element::shineGlow, v); }
    T& shineX(float v) { return put(&Element::shineX, v); }
    T& shineY(float v) { return put(&Element::shineY, v); }
    T& shineSize(float v) { return put(&Element::shineSize, v); }
    T& shineColor(const char* v) { return hue(&Element::shineColor, v); }
    T& wrap(bool v = true) { return put(&Element::wrap, v); }
    T& italic(bool v = true) { return put(&Element::italic, v); }
    T& tooltip(const char* v) { return str(&Element::tooltip, v); }
    T& event(const char* v) { return str(&Element::event, v); }
    T& hand(bool v = true) { return put(&Element::hand, v); }
    T& accentFill(bool v = true) { return put(&Element::accentFill, v); }
    T& dock(const char* v) { return put(&Element::dock, choice({"none", "top", "bottom", "left", "right"}, v)); }
    T& dockMargin(float v) { return put(&Element::dockMargin, v); }

private:
    T& self() { return *(T*)this; }

    template <class M> M& ref(M Element::*m) {
        static const Element z;
        auto& e = self().at((size_t)((const char*)&(z.*m) - (const char*)&z));
        return e.*m;
    }
};
}
