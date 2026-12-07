
// TestMFCDlg.h: 헤더 파일
//

#pragma once

// CTestMFCDlg 대화 상자
class CTestMFCDlg : public CDialogEx
{
// 생성입니다.
public:
	CTestMFCDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TESTMFC_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

private:
	FILE *fout;
	int x;
	int y;
	int nowTry;
	Board game;
	bool isMoveable[4];	//0 for up, 1 for down, 2 for left, 3 for right
	bool ignoreWin;
	bool colour;
	bool dontWrite;
	CPoint start_point;
	CPoint end_point;

// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void ResetGame();

	afx_msg void OnClose();
};
