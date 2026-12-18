#pragma once

#include "shape.h"

class EllipseShape : virtual public Shape
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new EllipseShape(); }
	const wchar_t* GetName() const override { return L"Ellipse"; }
	const char* GetClassName() const override { return "EllipseShape"; }
};