#pragma once

#include "shape.h"

class PointShape : virtual public Shape 
{
public:
	void Show(HDC) override;
	Shape* Clone() const override { return new PointShape(); }
};