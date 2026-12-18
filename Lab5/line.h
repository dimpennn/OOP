#pragma once

#include "shape.h"

class LineShape : virtual public Shape 
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new LineShape(); }
	const wchar_t* GetName() const override { return L"Line"; }
	const char* GetClassName() const override { return "LineShape"; }
};