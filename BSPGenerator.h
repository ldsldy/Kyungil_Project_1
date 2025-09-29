#pragma once
#include "Map.h"
#include "RandomNumberGenerator.h"

struct Room
{
	int x, y;
	int Width, Height;

	Room() : x(0), y(0), Width(0), Height(0) {}
	Room(int InX, int InY, int InWidth, int InHeight)
		:x(InX), y(InY), Width(InWidth), Height(InHeight) {}

	inline bool IsValid() const
	{
		return Width > 0 && Height > 0;
	}

	inline Point GetCenter() const
	{
		return Point(x + Width / 2, y + Height / 2);
	}

	inline Point GetRandomPoint() const
	{
		int RandX = x + 1 + GetRandomInt(0, Width - 2);
		int RandY = y + 1 + GetRandomInt(0, Height - 2);
		return Point(RandX, RandY);
	}
};

struct BSPNode
{
	int x, y, Width, Height; //맵 좌표, 크기
	BSPNode* Left;
	BSPNode* Right;
	bool IsLeaf;
	Room ContainedRoom;

	BSPNode(int InX, int InY, int InWidth, int InHeight)
		:x(InX), y(InY), Width(InWidth), Height(InHeight), Left(nullptr), Right(nullptr), IsLeaf(true){}

	~BSPNode()
	{
		delete Left;
		delete Right;
	}

	Point GetRoomCenter() const
	{
		//리프 노드이고 방이 유효하면 방 중심점 반환
		if (IsLeaf && ContainedRoom.IsValid())
		{
			return ContainedRoom.GetCenter();
		}
		//리프 노드가 아니면 자식 노드에서 방 중심점 찾기
		else if (!IsLeaf)
		{
			if (Left && Left->GetRoomCenter().x != 0)
				return Left->GetRoomCenter();
			if (Right && Right->GetRoomCenter().x !=0)
				return Right->GetRoomCenter();
		}
		//리프 노드이지만 방이 없다.
		return Point(0, 0);
	}
};

class BSPGenerator:public Map
{
private:
	BSPNode* Root;
	vector<Room> LeafRooms;

public:
	BSPGenerator() {};
	virtual ~BSPGenerator() {};

	//Map 클래스에서 벡터를 받아 BSP 트리 생성 및 맵 생성
	void GenerateMap(Map& InMap, int MinRoomSize = 10, int MaxDepth = 5);

	inline vector<Room> GetVectorRooms() const { return LeafRooms; }
private:
	//초기화, 정리
	void Init(Map& InMap);
	void Clear(Map& InMap);

	//BSP 트리 분할
	// InNode: 분할할 노드, MinRoomSize: 방의 최소 크기, InDepth: 현재 깊이, MaxDepth: 최대 깊이
	void SplitNode(BSPNode* InNode, int MinRoomSize, int InDepth, int MaxDepth);

	// 방 생성
	void CreateRooms(BSPNode* InNode, Map& InMap, int MinRoomSize);

	//복도 생성
	void CreateCorridors(BSPNode* InNodes, Map& InMap);

	//두 방을 연결하는 복도 생성
	// InCenter1, InCenter2: 연결할 두 방의 노드
	void ConnectRooms(const Point& InCenter1, const Point& InCenter2, Map& InMap);
};


