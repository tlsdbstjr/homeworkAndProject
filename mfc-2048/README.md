# MFC 2048 Puzzle

4×4 보드에서 같은 숫자의 타일을 합쳐 2048을 만드는 Windows 데스크톱 과제입니다. C++로 보드의 이동·병합·회전을 구현하고, MFC 대화 상자에서 키보드와 마우스 입력, 타일 그리기, 게임 진행 알림을 처리했습니다.

| 항목 | 내용 |
| --- | --- |
| 수업 | 객체지향프로그래밍 |
| 구현 언어 | C++ |
| UI | MFC `CDialogEx`, 메시지 맵, GDI |
| 개발 환경 | Visual Studio 2019, MSVC v142, Windows 10 SDK |

## Design

### Algorithm Flow

MFC 대화 상자가 보드를 그린 뒤 키보드와 마우스 입력을 받습니다. 보고서의 MFC 흐름도는 입력을 받아 화면을 갱신하는 과정을, 게임 흐름도는 보드를 초기화하고 타일을 추가하면서 승패를 판정하는 과정을 보여줍니다.

| [MFC Flowchart](./img/mfc-flowchart.jpg) | [Game Flowchart](./img/game-flowchart.jpg) |
| --- | --- |
| <img src="./img/mfc-flowchart.jpg" width="465" alt="MFC 초기화와 마우스·키보드 입력 처리 흐름도"> | <img src="./img/game-flowchart.jpg" width="243" alt="타일 생성과 승패 판정을 포함한 2048 게임 흐름도"> |

### MFC Message Handling

`PreTranslateMessage`에서 방향키를 WASD와 같은 `OnKeyDown` 처리기로 보냅니다. 이동할 수 있는 방향이면 타일을 밀고 빈 칸에 `2` 타일 생성을 시도한 뒤 `Invalidate`로 화면 갱신을 요청합니다. `OnPaint`는 `CPaintDC`와 `CBrush`로 타일을 그리고, 2048에 도달했거나 네 방향 모두 이동할 수 없을 때 대화 상자를 띄웁니다.

이동·회전 입력, 화면을 다시 그릴 때의 4×4 보드 상태, 승패와 종료를 작업 디렉터리의 `log.txt`에 이어 씁니다.

### Board Movement and Rotation

`Board`는 16개 `Block`을 상하좌우 포인터로 연결합니다. `PushBlocks`는 이동 방향의 끝에 가까운 칸부터 순회합니다. 각 `Block`의 `Push`는 같은 방향의 이웃 칸을 따라 재귀적으로 값을 이동하거나 병합합니다. 병합 플래그로 한 번의 입력에서 같은 타일이 다시 합쳐지는 것을 막습니다.

격자 안에서 시작한 드래그의 가로 방향에 따라 보드를 90° 회전합니다. `TurnBoard`가 왼쪽 위 기준 노드를 새 모서리로 바꾸고 각 `Block`의 이웃 포인터를 재배치하므로 타일의 숫자는 각 노드에 그대로 남습니다.

## Result Preview

| 컬러 모드 | 흑백 모드 |
| --- | --- |
| ![숫자별로 배경색을 지정한 2048 보드](./img/board-color.png) | ![같은 보드를 흰색 타일로 표시한 화면](./img/board-monochrome.png) |

과제 보고서에 기록된 실행 화면입니다. `C` 키로 보드 상태를 유지하면서 타일 색상만 전환합니다.

## Build and Run

1. Visual Studio에서 MSVC v142 C++ 도구 세트, 해당 아키텍처의 v142 MFC 구성 요소, Windows 10 SDK를 설치합니다.
2. [`TestMFC.sln`](./TestMFC/TestMFC.sln)을 열고 `Release | x64` 또는 `Release | x86`으로 빌드한 뒤 실행합니다.
3. 시작 안내 창을 닫고 아래 입력으로 플레이합니다.

| 입력 | 동작 |
| --- | --- |
| 방향키 / WASD | 해당 방향으로 타일 이동·병합 |
| 보드 안에서 좌우 드래그 | 오른쪽으로 드래그하면 시계 방향, 왼쪽으로 드래그하면 반시계 방향으로 90° 회전 |
| `C` | 컬러·흑백 전환 |
| `H` / `E` | 도움말 표시 / 종료 확인 |

## Files

| 경로 | 설명 |
| --- | --- |
| [`TestMFC/set2048.cpp`](./TestMFC/set2048.cpp) | 보드 연결, 이동·병합, 회전, 새 타일 생성 |
| [`TestMFC/TestMFCDlg.cpp`](./TestMFC/TestMFCDlg.cpp) | 메시지 처리, 타일 그리기, 게임 진행 알림, 파일 로그 |
| [`TestMFC/TestMFC.rc`](./TestMFC/TestMFC.rc) | 대화 상자와 아이콘 등 Windows 리소스 |
| [`report.pdf`](./report.pdf) | MFC 및 게임 흐름도, 알고리즘 설명, 실행 화면을 담은 과제 보고서 |
