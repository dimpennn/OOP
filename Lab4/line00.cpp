#include "pch.h"
#include "line00.h"

void Line00Shape::Show(HDC hdc)
{
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    const long R = 10; // радіус кружечків на кінцях

    LineShape::Show(hdc);

    Set(x1 - R, y1 - R, x1 + R, y1 + R);
    EllipseShape::Show(hdc);
    Set(x2 - R, y2 - R, x2 + R, y2 + R);
    EllipseShape::Show(hdc);

    Set(x1, y1, x2, y2);
}