#include "MapManager.h"

void Init()
{

}

Point  MapManager::GetPlayerSpawn() const
{
	if (!Rooms.empty())
	{
		return Rooms[0].GetCenter();
	}
	return Point(0, 0);
}

vector<Point> MapManager::GetTokenSpawns(int InCount) const
{
	vector<Point> TokenSpawns;
	for (int i = 1; TokenSpawns.size() < InCount; i++)
	{
		if (Rooms.size() > i)
			TokenSpawns.push_back(Rooms[i].GetRandomPoint());
		else
			break;
	}
	//토큰을 정해진 갯수만큼 생성 못하면 남은 토큰은 랜덤한 방(플레이어의 방을 제외한)에 추가 
	if (TokenSpawns.size() < InCount)
	{
		while (TokenSpawns.size() < InCount)
		{
			TokenSpawns.push_back(Rooms[GetRandomInt(1, Rooms.size())].GetRandomPoint());
		}
	}
	return TokenSpawns;
}

vector<Point> MapManager::GetEnemiesSpawn(int InCount) const
{
	vector<Point> EnemiesSpawns;
	for (int i = 1; EnemiesSpawns.size() < InCount; i++)
	{
		if (Rooms.size() > i)
			EnemiesSpawns.push_back(Rooms[i].GetCenter());
		else
			break;
	}
	//적을 정해진 갯수만큼 생성 못하면 남은 토큰은 랜덤한 방(플레이어의 방을 제외한)에 추가 
	if (EnemiesSpawns.size() < InCount)
	{
		while (EnemiesSpawns.size() < InCount)
		{
			EnemiesSpawns.push_back(Rooms[GetRandomInt(1, Rooms.size())].GetCenter());
		}
	}
	return EnemiesSpawns;
}

Point MapManager::GetExitSpawn() const
{
	if (!Rooms.empty())
	{
		//cout << "출구가 생성되었습니다.\n";
		//cout << "LeafRooms.bakc(): " << Rooms.back().x << ", " << Rooms.back().y << endl;
		 //마지막 방의 벽 바깥쪽에 벽 대신 생성(수정 예정)
		return Rooms.back().GetCenter();
	}
	return Point(-1, -1);
}

void MapManager::CashingRoomCenters(BSPGenerator& InBSPGenerator)
{
	Rooms = InBSPGenerator.GetVectorRooms();
}
