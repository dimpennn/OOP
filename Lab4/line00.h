#pragma once

#include "line.h"
#include "ellipse.h"

class Line00Shape : public LineShape, public EllipseShape
{
public:
    void Show(HDC) override;
    Shape* Clone() const override { return new Line00Shape(); }
};