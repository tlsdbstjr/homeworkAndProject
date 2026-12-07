#pragma once

class Block
{
private:
	int m_number, m_row, m_column;
	Block* m_pUp;
	Block* m_pDown;
	Block* m_pLeft;
	Block* m_pRight;
	bool Merged;
public:
	Block();
	Block(int row, int column);
	~Block();
	void setNum(int n);
	void setUp(Block* node);
	void setDown(Block* node);
	void setLeft(Block* node);
	void setRight(Block* node);
	void setMerge();
	int getNum();
	Block* getUp();
	Block* getDown();
	Block* getLeft();
	Block* getRight();
	bool isMerged();
	int getRow();
	int getColumn();
	void ResetMerged();
	void Push(int opt);
	void turn(int opt);
};

class Board
{
private:
	Block* m_pHead;
public:
	Board();
	~Board();
	Block* getBlock(int row, int column);
	Block* getBlock(int index);
	bool RandomInstanciate();
	void PushBlocks(int opt);	//opt: 1-up, 2-down, 3-left, 4-right
	void TurnBoard(int opt);	//positive opt:clockwise, neg opt:counter clock wise
	bool isMovable(int opt);
	bool isWin();
};
