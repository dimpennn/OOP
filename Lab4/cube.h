#pragma once

#include "line.h"
#include "rectangle.h"

class CubeShape : public LineShape, public RectShape
{
public:
    void Show(HDC) override;
    Shape* Clone() const override { return new CubeShape(); }
};