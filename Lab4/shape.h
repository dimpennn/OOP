#pragma once

#include "Resource.h"
#include <windows.h>

class Shape
{
protected:
	long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	bool isRubber = false;
public:
	virtual ~Shape() {}
	void Set(long x1,long y1,long x2,long y2);
	void SetRubber(bool rubber) { isRubber = rubber; }
	virtual void Show(HDC hdc) = 0;

	virtual Shape* Clone() const = 0;
};
