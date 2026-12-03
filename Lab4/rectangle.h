#pragma once

#include "shape.h"

class RectShape : virtual public Shape
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new RectShape(); }
};