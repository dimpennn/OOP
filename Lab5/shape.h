#pragma once

#include "Resource.h"
#include <windows.h>

class Shape
{
protected:
	long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	bool isRubber = false;
	bool isSelected = false;
public:
	virtual ~Shape() {}
	void Set(long x1,long y1,long x2,long y2);
	void GetCoords(long& x1, long& y1, long& x2, long& y2) const;

	void SetRubber(bool rubber) { isRubber = rubber; }
	void SetSelected(bool selected) { isSelected = selected; }
	virtual void Show(HDC hdc) = 0;

	virtual Shape* Clone() const = 0;
	virtual const wchar_t* GetName() const = 0;
	virtual const char* GetClassName() const = 0;
};
