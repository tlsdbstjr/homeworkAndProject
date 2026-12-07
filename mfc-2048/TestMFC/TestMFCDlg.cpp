
// TestMFCDlg.cpp: 구현 파일
//

#include <stdio.h>
#include "pch.h"
#include "framework.h"
#include "TestMFC.h"
#include "TestMFCDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTestMFCDlg 대화 상자



CTestMFCDlg::CTestMFCDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TESTMFC_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	x = 0; y = 0;
	isMoveable[0] = true;
	isMoveable[1] = true;
	isMoveable[2] = true;
	isMoveable[3] = true;
	fopen_s(&fout, "log.txt", "a");
	fprintf(fout, "[start]\n");
	nowTry = 1;
	ignoreWin = false;
	start_point.x = 0;
	start_point.y = 0;
	end_point.x = 0;
	end_point.y = 0;
	colour = true;
	dontWrite = false;
}

void CTestMFCDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTestMFCDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CTestMFCDlg 메시지 처리기

BOOL CTestMFCDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);
	SetWindowText(_T("2048"));

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	MoveWindow(0, 0, 384, 400);
	CRect rect;
	GetClientRect(&rect);
	x = (rect.Width() + 1) / 2;
	y = (rect.Height() + 1) / 2;
	game.RandomInstanciate();
	start_point.x = x + 128;
	start_point.y = y + 128;
	end_point.x = x + 128;
	end_point.y = y + 128;
	MessageBox(L"Hello! welcome to 2048.\nFor the win, you have to make a \"2048\"tile.\nYou can do follow:\n   Arrowkeys and WASD : Move tiles\n   Mouse drag : Turn tiles\n   C : change color/gray option\n   E : exit the game\n*Press H for help whenever you want to see this menu again*\nIf you want to see the registered history, check the \"log.txt\"file in the directory of this game.\nLet's start and enjoy the game!"
		, L"Welcom Message", MB_ICONASTERISK);
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

BOOL CTestMFCDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
		if (pMsg->wParam == VK_UP)
			OnKeyDown('w', 0, 0);
		else if (pMsg->wParam == VK_DOWN)
			OnKeyDown('s', 0, 0);
		else if (pMsg->wParam == VK_LEFT)
			OnKeyDown('a', 0, 0);
		else if (pMsg->wParam == VK_RIGHT)
			OnKeyDown('d', 0, 0);
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CTestMFCDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CTestMFCDlg::OnPaint()
{
	CPaintDC dc(this);

	const int grid_size = 64;

	CBrush brush1(RGB(255,255,255));	//white
	CBrush brush2(RGB(255,255,0));	//yellow
	CBrush brush4(RGB(255,127,0));	//Oragne
	CBrush brush8(RGB(0,255,0));	//green
	CBrush brush16(RGB(0,0,255));	//blue
	CBrush brush32(RGB(166,166,166));	//gray
	CBrush brush64(RGB(255,0,255));	//pink
	CBrush brush128(RGB(0,255,255));	//cyan
	CBrush brush256(RGB(128,0,128));	//purple
	CBrush brush512(RGB(112,48,160));	//violet
	CBrush brush1024(RGB(207,110,54));	//Brown
	CBrush brush2048(RGB(255,0,0));	//Red
	{
		int tempY = y - (grid_size * 2) + 2;
		int blockNum;
		for (int i = 0; i < 4; i++)
		{
			int tempX = x - (grid_size * 2) + 2;
			for (int j = 0; j < 4; j++)
			{
				blockNum = game.getBlock(i, j)->getNum();
				if (colour)
					switch (blockNum)
					{
					case 1:
						dc.SelectObject(brush1);
						break;
					case 2:
						dc.SelectObject(brush2);
						break;
					case 4:
						dc.SelectObject(brush4);
						break;
					case 8:
						dc.SelectObject(brush8);
						break;
					case 16:
						dc.SelectObject(brush16);
						break;
					case 32:
						dc.SelectObject(brush32);
						break;
					case 64:
						dc.SelectObject(brush64);
						break;
					case 128:
						dc.SelectObject(brush128);
						break;
					case 256:
						dc.SelectObject(brush256);
						break;
					case 512:
						dc.SelectObject(brush512);
						break;
					case 1024:
						dc.SelectObject(brush1024);
						break;
					case 2048:
						dc.SelectObject(brush2048);
						break;
					default:
						dc.SelectObject(brush2048);
						break;
					}
				else
					dc.SelectObject(brush1);
				dc.Rectangle(tempX, tempY, tempX + grid_size, tempY + grid_size);
				if (blockNum > 1)
				{
					CString SNum;
					SNum.Format(_T("%d"), blockNum);
					dc.SetBkMode(TRANSPARENT);
					dc.SetTextAlign(TA_CENTER);
					dc.TextOutW(tempX + (grid_size / 2), tempY + (grid_size * 3 / 8), SNum);
				}
				tempX += grid_size - 1;
			}
			tempY += grid_size - 1;
		}
		if (!dontWrite)
		{
			for (int i = 0; i < 4; i++)
			{
				fprintf(fout, "[  ");
				for (int j = 0; j < 4; j++)
				{
					int printNum = game.getBlock(i, j)->getNum();
					if (printNum != 1)
					{
						fprintf(fout, "%-5d ", printNum);
					}
					else
						fprintf(fout, "-     ");
				}
				fprintf(fout, " ]\n");
			}
			fprintf(fout, "\n");
		}
		else
			dontWrite = false;
		if (game.isWin() && !ignoreWin)
		{
			fprintf(fout, "Win!!\n");
			if (MessageBox(L"Continue?", L"WIN!!", MB_YESNO | MB_ICONINFORMATION) == IDYES)
			{
				ignoreWin = true;
			}
			else
			{
				AfxGetMainWnd()->PostMessageW(WM_CLOSE);
			}
		}
		{
			bool isLose = true;
			for (int i = 0; i < 4; i++)
			{
				isMoveable[i] = game.isMovable(i + 1);
				if (isMoveable[i])
					isLose = false;
			}
			if (isLose)
			{
				if (!ignoreWin)
				{
					fprintf(fout, "Lose\n");
					if (MessageBox(L"Do you want new game?", L"Lose!!", MB_YESNO | MB_ICONSTOP) == IDYES)
					{
						ResetGame();
					}
					else
					{
						AfxGetMainWnd()->PostMessageW(WM_CLOSE);
					}
				}
				else
				{
					fprintf(fout, "Finish\n");
					if (MessageBox(L"Do you want new game?", L"Finish!", MB_YESNO | MB_ICONSTOP) == IDYES)
					{
						ResetGame();
					}
					else
					{
						AfxGetMainWnd()->PostMessageW(WM_CLOSE);
					}

				}
			}
		}
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CTestMFCDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CTestMFCDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch (nChar)
	{
	case 'w':
	case 'W':
		if (!isMoveable[0])
			break;
		game.PushBlocks(1);
		game.RandomInstanciate();
		fprintf(fout, "%d. Key_Up\n", nowTry++);
		Invalidate(TRUE);
		break;
	case 's':
	case 'S':
		if (!isMoveable[1])
			break;
		game.PushBlocks(2);
		game.RandomInstanciate();
		fprintf(fout, "%d. Key_Down\n", nowTry++);
		Invalidate(TRUE);
		break;
	case 'a':
	case 'A':
		if (!isMoveable[2])
			break;
		game.PushBlocks(3);
		game.RandomInstanciate();
		fprintf(fout, "%d. Key_Left\n", nowTry++);
		Invalidate(TRUE);
		break;
	case 'd':
	case 'D':
		if (!isMoveable[3])
			break;
		game.PushBlocks(4);
		game.RandomInstanciate();
		fprintf(fout, "%d. Key_Right\n", nowTry++);
		Invalidate(TRUE);
		break;
	case 'h':
	case 'H':
		MessageBox(L"Hello, again!\nFor the win, you have to make a \"2048\"tile.\nYou can do follow:\n   Arrowkeys and WASD : Move tiles\n   Mouse drag : Turn tiles\n   C : change color/gray option\n   E : exit the game\n*Press H for help whenever you want to see this menu again*\nIf you want to see the history, check the \"log.txt\"file in the directory of this game.\nLet's start and enjoy the game!"
			, L"Help Message", MB_ICONASTERISK | MB_OK);
		break;
	case 'c':
	case 'C':
		colour = !colour;
		dontWrite = true;
		Invalidate(TRUE);
		break;
	case 'e':
	case 'E':
		if(MessageBox(L"Are you sure to exit the game?", L"EXIT", MB_ICONHAND | MB_YESNO) == IDYES)
			AfxGetMainWnd()->PostMessageW(WM_CLOSE);
		break;
	default:
		break;
	}
	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CTestMFCDlg::ResetGame()
{
	nowTry = 1;
	ignoreWin = false;
	for (int i = 0; i < 16; i++)
	{
		game.getBlock(i)->setNum(1);
	}
	game.RandomInstanciate();
	fprintf(fout, "\n[reset]\n[start]\n");
	Invalidate(TRUE);
}


void CTestMFCDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (point.x > x - 126 && point.y > y - 126 && point.x < x + 126 && point.y < y + 126)
	{
		start_point = point;
		SetCapture();
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}


void CTestMFCDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (start_point.x < x + 128)
	{
		end_point = point;
		game.TurnBoard(end_point.x - start_point.x);
		fprintf(fout, "%d. Mouse_%s_to_%s\n", nowTry++, 
			end_point.x - start_point.x > 0 ? "Left" : "Right", 
			end_point.x - start_point.x > 0 ? "Right" : "Left");
		RedrawWindow();
		ReleaseCapture();
		start_point.x = x + 128;
		start_point.y = y + 128;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}


void CTestMFCDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	fprintf(fout, "[Exit]\n\n");
	fclose(fout);
	CDialogEx::OnClose();
}