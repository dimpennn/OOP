#pragma once

#include "shape.h"

class RectShape : virtual public Shape
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new RectShape(); }
	const wchar_t* GetName() const override { return L"Rectangle"; }
	const char* GetClassName() const override { return "RectShape"; }
};