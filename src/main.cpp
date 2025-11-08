#include <stdio.h>
#include <stdint.h>
#include <Windows.h>

#ifdef _UNICODE
	#include <tchar.h>
#endif

#ifdef _DEBUG
	#include <crtdbg.h>
#endif

//#define DIRECTX_LOOP

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
int32_t InitWindow(HINSTANCE hInstance, WNDCLASS *pWndClass, HWND *hWnd, int32_t Width, int32_t Height);

INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
	WNDCLASS wc;
	HWND hWnd;

	MSG msg;
	BOOL b;

	int32_t Width;
	int32_t Height;
	int32_t r;

	#ifdef _DEBUG
	{
		_CrtSetDbgFlag( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
		_CrtSetReportMode( _CRT_ERROR, _CRTDBG_MODE_DEBUG);
	}
	#endif

	Width  = 960;
	Height = 640;

	r = InitWindow(hInstance, &wc, &hWnd, Width, Height);
	if((r == 0) && (hWnd != NULL))
	{
		//ShowWindow(hWnd, SW_MAXIMIZE);
		ShowWindow(hWnd, nCmdShow);
		UpdateWindow(hWnd);

		msg.message = WM_NULL;

		while(msg.message != WM_QUIT)
		{
			#ifdef DIRECTX_LOOP
				b = PeekMessage(&msg, NULL, 0, 0, PM_REMOVE);
			#else
				b = GetMessage(&msg, NULL, 0, 0);
			#endif

			if(b)
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			else
			{
				Sleep(10);
			}
		}
	}

	UnregisterClass(wc.lpszClassName, hInstance);

    return 0;
}

int32_t InitWindow(HINSTANCE hInstance, WNDCLASS *pWndClass, HWND *hWnd, int32_t Width, int32_t Height)
{
	int32_t r;

	#ifndef _UNICODE
		const char *pName;
	#else
		const wchar_t *pName;
	#endif

	RECT rect;
	int32_t WndW;
	int32_t WndH;

	*hWnd = NULL;

	pWndClass->style         = CS_DBLCLKS;
	pWndClass->lpfnWndProc   = WndProc;
	pWndClass->cbClsExtra    = 0;
	pWndClass->cbWndExtra    = 0;
	pWndClass->hInstance     = hInstance;
	pWndClass->hIcon         = LoadIcon(NULL, IDI_APPLICATION);
	pWndClass->hCursor       = LoadCursor(NULL, IDC_ARROW);
	pWndClass->hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	pWndClass->lpszMenuName  = NULL;

	#ifndef _UNICODE
		pWndClass->lpszClassName = "BlackWindow";
		pName = "BlackWindow";
	#else
		pWndClass->lpszClassName = L"BlackWindow";
		pName = L"BlackWindow";
	#endif
	
	r = RegisterClass(pWndClass);
	if(!r)
	{
		return 1;
	}

	rect.left   = 0;
	rect.top    = 0;
	rect.right  = GetSystemMetrics(SM_CXSCREEN);
	rect.bottom = GetSystemMetrics(SM_CYSCREEN);
	//rect.right  = Width;
	//rect.bottom = Height;

	AdjustWindowRect(&rect, WS_POPUP | WS_VISIBLE, FALSE);
	//AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW | WS_VISIBLE, FALSE);
	WndW = rect.right - rect.left;
	WndH = rect.bottom - rect.top;

	*hWnd = CreateWindow(pWndClass->lpszClassName, pName, WS_POPUP | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, WndW, WndH, NULL, NULL, hInstance, NULL);
	//*hWnd = CreateWindow(pWndClass->lpszClassName, pName, WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, WndW, WndH, NULL, NULL, hInstance, NULL);

	//GetWindowRect(*hWnd, &rect);
	//WndW = GetSystemMetrics(SM_CXSCREEN);
	//WndH = GetSystemMetrics(SM_CYSCREEN);

	return 0;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch(msg)
	{
		case WM_LBUTTONDOWN:
			break;

		case WM_MBUTTONDBLCLK:
			break;

		case WM_MOUSEMOVE:
			break;

		case WM_KEYDOWN:
			switch(wParam)
			{
				case 'Q':
					PostQuitMessage(0);
					break;

				case 'D':
					break;

				default:
					break;
			}
			break;

		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		default:
			return DefWindowProc(hWnd, msg, wParam, lParam);
	}

	return 0;
}
