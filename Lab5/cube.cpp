#include "pch.h"
#include "cube.h"

void CubeShape::Show(HDC hdc)
{
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long dx = (x2 - x1) / 3;
    long dy = (y2 - y1) / 3;

    // Передня грань
    long cx1 = (x1 + x2) / 2;
    long cy1 = (y1 + y2) / 2;
    Set(cx1, cy1, x2, y2);
    RectShape::Show(hdc);

    // Задня грань
    long bx1 = x1 + dx, by1 = y1 - dy;
    long bx2 = x2 + dx, by2 = y2 - dy;
    long cx2 = (bx1 + bx2) / 2;
    long cy2 = (by1 + by2) / 2;
    Set(cx2, cy2, bx2, by2);
    RectShape::Show(hdc);

    // 4 ребра
    Set(x1, y1, bx1, by1); LineShape::Show(hdc);
    Set(x2, y1, bx2, by1); LineShape::Show(hdc);
    Set(x2, y2, bx2, by2); LineShape::Show(hdc);
    Set(x1, y2, bx1, by2); LineShape::Show(hdc);

    Set(x1, y1, x2, y2);
}