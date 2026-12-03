#include "pch.h"
#include "rectangle.h"

void RectShape::Show(HDC hdc)
{
	HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));		//пензль -> у hdc 

	long xcentr = (2 * xs1) - xs2;
	long ycentr = (2 * ys1) - ys2;

	Rectangle(hdc, xcentr, ycentr, xs2, ys2);

	SelectObject(hdc, hBrushOld);  //відновлюється пензль-попередник 
}