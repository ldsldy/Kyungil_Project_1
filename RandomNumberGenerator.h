#pragma once
#include <random>

inline std::mt19937* GetRng() //rng는 전역 난수 생성기
{
	thread_local static std::mt19937 rng(std::random_device{}());
	return &rng;
}

inline int GetRandomInt(int Min, int Max)
{ 
	return(*GetRng())() % (Max - Min + 1) + Min;
}

