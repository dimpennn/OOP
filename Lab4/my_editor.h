#pragma once

#include "Resource.h"
#include <windows.h>
#include "shape.h"

class MyEditor
{
private:
	Shape** pshape = nullptr;
	Shape* pcurrent = nullptr;
	int capacity = 0;
	int count = 0;
	bool isDrawing = false;
	long xstart = 0, ystart = 0, xend = 0, yend = 0;

	int currentMenu = 0;
	HWND hWndToolbar = nullptr;
	void AddShape(Shape* pShape);
	void UpdateToolbarButtons();

public:
	MyEditor(void);
	~MyEditor();

	void Start(Shape*, int menuId = 0);
	void OnLBdown(HWND);
	void OnLBup(HWND);
	void OnMouseMove(HWND);
	void OnPaint(HWND, HDC);
	
	void OnCreate(HWND);
	void OnSize(HWND);
	void OnNotify(HWND, WPARAM, LPARAM);
	void OnInitMenuPopup(HWND, WPARAM);
};