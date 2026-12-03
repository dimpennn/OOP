#include "pch.h"
#include "point.h"

void PointShape::Show(HDC hdc)
{
	const long R = 3; // радіус крапки в пікселях

	if (isRubber)
	{
		HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
		Ellipse(hdc, xs1 - R, ys1 - R, xs1 + R, ys1 + R);
		SelectObject(hdc, hBrushOld);
	}
	else
	{
		HBRUSH hBrushPoint = CreateSolidBrush(RGB(0, 0, 0));
		HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrushPoint);

		Ellipse(hdc, xs1 - R, ys1 - R, xs1 + R, ys1 + R);

		SelectObject(hdc, hBrushOld);
		DeleteObject(hBrushPoint);
	}
}