#include "pch.h"
#include "point.h"

void PointShape::Show(HDC hdc)
{
	const long R = isSelected ? 5 : 3;; // радіус крапки в пікселях

	if (isRubber)
	{
		HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
		Ellipse(hdc, xs1 - R, ys1 - R, xs1 + R, ys1 + R);
		SelectObject(hdc, hBrushOld);
	}
	else
	{
		COLORREF color = isSelected ? RGB(220, 0, 0) : RGB(0, 0, 0);
		HBRUSH hBrushPoint = CreateSolidBrush(RGB(0, 0, 0));
		HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrushPoint);

		Ellipse(hdc, xs1 - R, ys1 - R, xs1 + R, ys1 + R);

		SelectObject(hdc, hBrushOld);
		DeleteObject(hBrushPoint);
	}
}