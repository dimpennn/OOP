#pragma once

#include "shape.h"

class PointShape : virtual public Shape 
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new PointShape(); }
	const wchar_t* GetName() const override { return L"Point"; }
	const char* GetClassName() const override { return "PointShape"; }
};