#pragma once

#include "shape.h"

class LineShape : virtual public Shape 
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new LineShape(); }
};