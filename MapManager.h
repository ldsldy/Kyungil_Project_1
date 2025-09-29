#pragma once
#include "Map.h"
#include "BSPGenerator.h"

//방을 관리하며 스폰 위치 제공
//맵을 프린트
//맵 이동 가능한지 확인
class MapManager
{
private:
	vector<Room> Rooms; //방 중심 좌표 저장
public:
	//inline vector<Point> GetRoomCenters() const { return RoomCenters; }
	//inline void AddRoomCenter(const Point& Center) { RoomCenters.push_back(Center); }
	//inline void ClearRoomCenters() { RoomCenters.clear(); };
	// 방 정보

	//초기화
	void Init();


	//스폰 관리
	Point GetPlayerSpawn() const;
	vector<Point> GetTokenSpawns(int InCount) const;
	vector<Point> GetEnemiesSpawn(int InCount) const;
	Point GetExitSpawn() const;
private:
	//방 정보 캐싱
	void CashingRoomCenters(BSPGenerator& InBSPGenerator);
};

