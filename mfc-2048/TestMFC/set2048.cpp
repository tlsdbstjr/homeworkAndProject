#include "set2048.h"
#include "pch.h"
#include <random>

Block::Block()
{
	m_number = 1;
	m_row = -1;
	m_column = -1;
	m_pUp = nullptr;
	m_pDown = nullptr;
	m_pLeft = nullptr;
	m_pRight = nullptr;;
	Merged = false;
}

Block::Block(int row, int column)
{
	m_number = 1;
	m_row = row;
	m_column = column;
	m_pUp = nullptr;
	m_pDown = nullptr;
	m_pLeft = nullptr;
	m_pRight = nullptr;
	Merged = false;
}

Block::~Block()
{
}

void Block::setNum(int n)
{
	m_number = n;
}

void Block::setUp(Block* node)
{
	m_pUp = node;
}

void Block::setDown(Block* node)
{
	m_pDown = node;
}

void Block::setLeft(Block* node)
{
	m_pLeft = node;
}

void Block::setRight(Block* node)
{
	m_pRight = node;
}

void Block::setMerge()
{
	Merged = true;
}

int Block::getNum()
{
	return m_number;
}

Block* Block::getUp()
{
	return m_pUp;
}

Block* Block::getDown()
{
	return m_pDown;
}

Block* Block::getLeft()
{
	return m_pLeft;
}

Block* Block::getRight()
{
	return m_pRight;
}

bool Block::isMerged()
{
	return Merged;
}

int Block::getRow()
{
	return m_row;
}

int Block::getColumn()
{
	return m_column;
}

void Block::ResetMerged()
{
	Merged = false;
}

void Block::Push(int opt)
{
	Block* next;
	switch (opt)
	{
	case 1:	//up
		next = getUp();
		break;
	case 2:	//down
		next = getDown();
		break;
	case 3:	//left
		next = getLeft();
		break;
	case 4:	//right
		next = getRight();
		break;
	default:
		next = nullptr;
		break;
	}
	if (next == nullptr || m_number == 1)
		return;
	if (next->getNum() == 1)
	{
		next->setNum(m_number);	//push
		m_number = 1;
	}
	else
	{
		if ((!next->isMerged())&&(!Merged))
		{
			if (next->getNum() == m_number)
			{
				next->setNum(m_number * 2);
				m_number = 1;
				next->setMerge();
			}
			else
				return;
		}
		else
			return;
	}
	next->Push(opt);
}

void Block::turn(int opt)
{
	if (opt > 0)
	{
		Block* up = m_pUp;
		m_pUp = m_pLeft;
		m_pLeft = m_pDown;
		m_pDown = m_pRight;
		m_pRight = up;
	}
	else if (opt < 0)
	{
		Block* up = m_pUp;
		m_pUp = m_pRight;
		m_pRight = m_pDown;
		m_pDown = m_pLeft;
		m_pLeft = up;
	}
}

Board::Board()
{
	Block* Prev = new Block(0,0);
	Block* now = nullptr;
	m_pHead = Prev;
	for (int i = 1; i <= 3; i++)
	{
		now = new Block(i,0);
		Prev->setDown(now);
		now->setUp(Prev);
		Prev = now;
	}
	Prev = m_pHead;
	now = nullptr;
	for (int i = 1; i < 4; i++)
	{
		now = new Block(0,i);
		Prev->setRight(now);
		now->setLeft(Prev);
		Prev = now;
	}
	Prev = m_pHead->getRight();
	now = m_pHead->getDown();
	for (int i = 1; i <= 3; i++)
	{
		Block* newB = nullptr;
		Block* upperB = Prev;
		Block* leftB = now;
		for (int j = 1; j <= 3; j++)
		{
			newB = new Block(i,j);
			upperB->setDown(newB);
			leftB->setRight(newB);
			newB->setUp(upperB);
			newB->setLeft(leftB);
			upperB = upperB->getRight();
			leftB = leftB->getRight();
		}
		Prev = Prev->getDown();
		now = now->getDown();
	}
}

Board::~Board()
{
	for (int i = 3; i >= 0; i--)
	{
		Block* now = getBlock(i, 0);
		Block* next = nullptr;
		for (int j = 0; j < 4; j++)
		{
			next = now->getRight();
			delete now;
			now = next;
		}
	}
}

Block* Board::getBlock(int row, int column)
{
	Block* now = m_pHead;
	for (int i = 0; i < row; i++)
		now = now->getDown();
	for (int i = 0; i < column; i++)
		now = now->getRight();
	return now;
}

Block* Board::getBlock(int index)
{
	return getBlock(index / 4, index % 4);
}

bool Board::RandomInstanciate()
{
	int rIndex;
	Block* now;
	bool insertable = false;
	std::random_device r;
	std::mt19937 gen(r());
	std::uniform_int_distribution<int> dis(0, 15);
	for (int i = 0; i < 15; i++)
	{
		now = getBlock(i);
		if (now->getNum() == 1)
		{
			insertable = true;
			break;
		}
	}
	if (!insertable)
		return false;
	while (true)
	{
		rIndex = dis(gen);
		now = getBlock(rIndex);
		if (now->getNum() == 1)
		{
			now->setNum(2);
			break;
		}
	}
	return true;
}

void Board::PushBlocks(int opt)
{
	Block* nowRow = nullptr;
	if (opt == 1)	//up
	{
		nowRow = m_pHead->getDown();
		for (int i = 0; i < 3; i++)
		{
			Block* now = nowRow;
			for (int j = 0; j < 4; j++)
			{
				now->Push(opt);
				now = now->getRight();
			}
			nowRow = nowRow->getDown();
		}
	}
	else if (opt == 2)	//down
	{
		nowRow = m_pHead->getDown()->getDown();
		for (int i = 0; i < 3; i++)
		{
			Block* now = nowRow;
			for (int j = 0; j < 4; j++)
			{
				now->Push(opt);
				now = now->getRight();
			}
			nowRow = nowRow->getUp();
		}
	}
	else if (opt == 3)	//left
	{
		nowRow = m_pHead->getRight();
		for (int i = 0; i < 3; i++)
		{
			Block* now = nowRow;
			for (int j = 0; j < 4; j++)
			{
				now->Push(opt);
				now = now->getDown();
			}
			nowRow = nowRow->getRight();
		}
	}else if (opt == 4)	//right
	{
		nowRow = m_pHead->getRight()->getRight();
		for (int i = 0; i < 3; i++)
		{
			Block* now = nowRow;
			for (int j = 0; j < 4; j++)
			{
				now->Push(opt);
				now = now->getDown();
			}
			nowRow = nowRow->getLeft();
		}
	}
	for (int i = 0; i < 16; i++)
	{
		getBlock(i)->ResetMerged();
	}
}

void Board::TurnBoard(int opt)
{
	if (opt == 0)
		return;
	Block* now = m_pHead;
	Block* right;
	Block* down;
	if (opt > 0)
	{
		m_pHead = m_pHead->getDown()->getDown()->getDown();
	}
	else if (opt < 0)
	{
		m_pHead = m_pHead->getRight()->getRight()->getRight();
	}
	for (int i = 0; i < 4; i++)
	{
		down = now->getDown();
		for (int j = 0; j < 4; j++)
		{
			right = now->getRight();
			now->turn(opt);
			now = right;
		}
		now = down;
	}
}

bool Board::isMovable(int opt)
{
	Block* now = nullptr;
	for (int i = 0; i < 16; i++)
	{
		int num;
		now = getBlock(i);
		num = now->getNum();
		if (num == 1)
			continue;
		switch (opt)
		{
		case 1:
			now = now->getUp();
			break;
		case 2:
			now = now->getDown();
			break;
		case 3:
			now = now->getLeft();
			break;
		case 4:
			now = now->getRight();
			break;
		default:
			now = nullptr;
			break;
		}
		if (now == nullptr)
			continue;
		if (now->getNum() == 1 || now->getNum() == num)
			return true;
	}
	return false;
}

bool Board::isWin()
{
	for (int i = 0; i < 16; i++)
	{
		if (getBlock(i)->getNum() >= 2048)
			return true;
	}
	return false;
}