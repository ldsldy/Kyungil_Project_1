#include "BSPGenerator.h"
#include "Map.h"
#include <algorithm>
#include <iostream>

void BSPGenerator::GenerateMap(Map& InMap, int MinRoomSize, int MaxDepth)
{
	//초기화
	Init(InMap);

	//루트 노드 생성 (맵 테두리는 제외)
	Root = new BSPNode(0, 0, InMap.GetWidth(), InMap.GetHeight());
	
	//BSP 트리 분할
	SplitNode(Root, MinRoomSize, 0, MaxDepth);
	
	//방 생성
	CreateRooms(Root, InMap, MinRoomSize);
	
	//복도 생성
	CreateCorridors(Root, InMap);
}

void BSPGenerator::Init(Map& InMap)
{
	InMap.Init();
	delete Root;
	Root = nullptr;
	LeafRooms.clear();
}

void BSPGenerator::Clear(Map& InMap)
{
	Init(InMap);
}

void BSPGenerator::SplitNode(BSPNode* InNode, int MinRoomSize, int InDepth, int MaxDepth)
{
	//노드가 없고 최대 깊이에 도달했으면 종료
	if (!InNode || InDepth >= MaxDepth) 
		return;

	//분할 할 수 있는 최소 크기
	int MinRegionLength = MinRoomSize * 2 + 1;

	// 나누어도 방을 만들 수 없는 크기(방이 2개 들어가는 사이즈)인 경우 종료
	if (InNode->Width <= MinRegionLength && InNode->Height <= MinRegionLength)
		return;
	
	// 분할 방향 결정
	bool SplitHorizontally = false;

	// 가로로 긴 경우 수직 분할
	if (InNode->Width > InNode->Height && InNode->Width > MinRegionLength)
		SplitHorizontally = false;
	// 세로로 긴 경우 수평 분할
	else if (InNode->Height > InNode->Width && InNode->Height > MinRegionLength)
		SplitHorizontally = true;
	// 같으면 랜덤
	else if (InNode->Width > MinRegionLength && InNode->Height > MinRegionLength)
		SplitHorizontally = GetRandomInt(0,1);
	else
		return;

	// 분할 위치 
	int SplitPos;
	//수평으로 분할
	if (SplitHorizontally)
	{
		//적어도 한 곳에는 방이 들어갈 수 있도록 분할 위치 결정 
		SplitPos = 1 + GetRandomInt(0,InNode->Width - MinRoomSize -2);
		InNode->Left = new BSPNode(InNode->x, InNode->y, InNode->Width, SplitPos);
		InNode->Right = new BSPNode(InNode->x, InNode->y + SplitPos, InNode->Width, InNode->Height - SplitPos);
	}
	//수직으로 분할
	else
	{
		SplitPos = 1 + GetRandomInt(0, InNode->Height - MinRoomSize - 2);
		InNode->Left = new BSPNode(InNode->x, InNode->y, SplitPos, InNode->Height);
		InNode->Right = new BSPNode(InNode->x + SplitPos, InNode->y, InNode->Width - SplitPos, InNode->Height);
	}

	//현재 노드는 더 이상 리프 노드가 아님
	InNode->IsLeaf = false;

	//재귀적으로 자식 노드 분할
	SplitNode(InNode->Left, MinRoomSize, InDepth+1, MaxDepth);
	SplitNode(InNode->Right, MinRoomSize, InDepth + 1, MaxDepth);
}

void BSPGenerator::CreateRooms(BSPNode* InNode, Map& InMap, int MinRoomSize)
{
	if (!InNode)
		return;

	if (InNode->IsLeaf)
	{
		// 영역이 충분히 크면 방 생성
		if (InNode->Width >= MinRoomSize+2 && InNode->Height >= MinRoomSize + 2)
		{
			//벽 2개 두께 고려한 랜덤한 방 크기 (3도 변수로 만들기)
			int RoomWidth = max(MinRoomSize, InNode->Width - 2 - GetRandomInt(0,MinRoomSize));
			int RoomHeight = max(MinRoomSize, InNode->Height - 2 - GetRandomInt(0, MinRoomSize));
	
			//영역 안의 랜덤한 위치에 방 배치 (시작위치 벽 두께 고려)
			int RoomX = InNode->x +1 + GetRandomInt(0, InNode->Width - RoomWidth - 1);
			int RoomY = InNode->y +1 + GetRandomInt(0, InNode->Height - RoomHeight - 1);
	
			//노드에 방 정보 저장
			InNode->ContainedRoom = Room(RoomX, RoomY, RoomWidth, RoomHeight);
	
			//벡터에 방 정보를 저장
			if (InNode->ContainedRoom.IsValid()) 
			{
				LeafRooms.push_back(InNode->ContainedRoom);
			}
			//cout << "Room Created at (" << RoomX << "," << RoomY << ") Size: " << RoomWidth << "x" << RoomHeight << endl;
	
			//맵에 방 생성
			for (int y = RoomY; y < RoomY + RoomHeight; y++)
			{
				for (int x = RoomX; x < RoomX + RoomWidth; x++)
				{
					if (InMap.IsValidPosition(x, y))  // 없이도 한번 돌려보기
					{
						InMap.SetCell(x, y, CellType::Floor);
	
					}
				}
			}
		}
	}
	else
	{
		//cout << "방생성 ";
		//재귀적으로 자식 노드에 방 생성
		CreateRooms(InNode->Left, InMap, MinRoomSize);
		CreateRooms(InNode->Right, InMap,MinRoomSize);
	}
}

void BSPGenerator::CreateCorridors(BSPNode* InNode, Map& InMap)
{
	if (!InNode || InNode->IsLeaf) 
		return;

	//자식 노드들에 대해 복도 생성
	CreateCorridors(InNode->Left, InMap);
	CreateCorridors(InNode->Right, InMap);

	//좌우 자식의 방들을 연결
	if (InNode->Left && InNode->Right)
	{
		Point CenterLeft = InNode->Left->GetRoomCenter();
		Point CenterRight = InNode -> Right->GetRoomCenter();

		if (CenterLeft.x > 0 && CenterLeft.y > 0 && CenterRight.x > 0 && CenterRight.y > 0)
		{
			ConnectRooms(CenterLeft, CenterRight, InMap);
		}
	}
}

void BSPGenerator::ConnectRooms(const Point& InCenter1, const Point& InCenter2, Map& InMap)
{
	if (GetRandomInt(0,1))
	{
		//수평-수직 순서로 복도 생성
		int StartX = min(InCenter1.x, InCenter2.x);
		int EndX = max(InCenter1.x, InCenter2.x);
		//수평 복도 생성
		for (int x = StartX; x <= EndX; x++)
		{
			if (IsValidPosition(x, InCenter1.y)) // 없이도 한번 돌려보기
				InMap.SetCell(x, InCenter1.y, CellType::Floor);
		}
	
		//수직 복도 생성
		int StartY = min(InCenter1.y, InCenter2.y);
		int EndY = max(InCenter1.y, InCenter2.y);
		for (int y = StartY; y <= EndY; y++)
		{
			if (IsValidPosition(InCenter2.x, y))
				InMap.SetCell(InCenter2.x, y, CellType::Floor);
		}
	}
	else
	{
		//수직-수평 순서로 복도 생성
 		int StartY = min(InCenter1.y, InCenter2.y);
		int EndY = max(InCenter1.y, InCenter2.y);
		//수직 복도
		for (int y = StartY; y <= EndY; y++)
		{
			if (IsValidPosition(InCenter1.x, y))
				InMap.SetCell(InCenter1.x, y, CellType::Floor);
		}
		//수평 복도
		int StartX = min(InCenter1.x, InCenter2.x);
		int EndX = max(InCenter1.x, InCenter2.x);
		for (int x = StartX; x <= EndX; x++)
		{
			if (IsValidPosition(x, InCenter2.y))
				InMap.SetCell(x, InCenter2.y, CellType::Floor);
		}
	}
}