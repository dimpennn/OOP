#pragma once

#include "shape.h"

class EllipseShape : virtual public Shape
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new EllipseShape(); }
};