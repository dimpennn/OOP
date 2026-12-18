#pragma once

#include "line.h"
#include "rectangle.h"

class CubeShape : public LineShape, public RectShape
{
public:
    void Show(HDC) override;
    Shape* Clone() const override { return new CubeShape(); }
    const wchar_t* GetName() const override { return L"Cube"; }
    const char* GetClassName() const override { return "CubeShape"; }
};