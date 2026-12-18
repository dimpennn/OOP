#pragma once

#include "Resource.h"
#include <windows.h>
#include <vector>
#include <string>
#include "shape.h"

class MyEditor
{
private:
	static MyEditor* p_instance;

	MyEditor();
	MyEditor(const MyEditor&) = delete;
	MyEditor& operator=(const MyEditor&) = delete;

	Shape** pshape = nullptr;
	Shape* pcurrent = nullptr;
	int capacity = 0;
	int count = 0;
	int selectedIndex = -1;

	std::vector<Shape*> prototypes;
	std::wstring currentFilePath;
	bool isModified = false;

	bool isDrawing = false;
	long xstart = 0, ystart = 0, xend = 0, yend = 0;

	int currentMenu = 0;
	HWND hWndToolbar = nullptr;

	void AddShape(Shape* pShape);
	void UpdateToolbarButtons();

public:
	~MyEditor();

	static MyEditor* getInstance();
	static void destroyInstance();

	void RegisterPrototype(Shape* proto);

	void Start(Shape*, int menuId = 0);
	void OnLBdown(HWND);
	bool OnLBup(HWND);
	void OnMouseMove(HWND);
	void OnPaint(HWND, HDC);
	
	void OnCreate(HWND);
	void OnSize(HWND);
	void OnNotify(HWND, WPARAM, LPARAM);
	void OnInitMenuPopup(HWND, WPARAM);

	int GetCount() const { return count; }
	const Shape* GetShape(int index) const;
	const Shape* GetLastShape() const;
	void SelectShape(int index);
	void RemoveShape(int index);
	void ClearShapes();

	void NewDocument();
	bool SaveToFile(const wchar_t* filename);
	bool LoadFromFile(const wchar_t* filename);
	const std::wstring& GetCurrentFilePath() const { return currentFilePath; }
	bool HasFilePath() const { return !currentFilePath.empty(); }
	bool IsModified() const { return isModified; }
};