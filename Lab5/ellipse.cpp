#include "pch.h"
#include "ellipse.h"

void EllipseShape::Show(HDC hdc)
{
	if (isRubber)
	{
		HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
		Ellipse(hdc, xs1, ys1, xs2, ys2);
		SelectObject(hdc, hBrushOld);
	}
	else
	{
		HBRUSH hBrushEllipse = CreateSolidBrush(RGB(255, 128, 0));
		HBRUSH hBrushOldEllipse = (HBRUSH)SelectObject(hdc, hBrushEllipse);

		Ellipse(hdc, xs1, ys1, xs2, ys2);

		SelectObject(hdc, hBrushOldEllipse);
		DeleteObject(hBrushEllipse);
	}
}