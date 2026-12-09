#pragma once

#include <chrono>
#include <thread>
#include <cstdint>
#include "Logger.h"


class FrameTracker
{
public:
	using Clock = std::chrono::high_resolution_clock;

public:
	FrameTracker();

	void BeginFrame();
	void EndFrame();

	void LimitFPS(uint32_t targetFPS);

	float GetFrameTime() const;
	float GetFPS() const;
	uint64_t GetFrameCount() const;

private:
	std::chrono::time_point<Clock> m_frameStart;

	float m_frameTime = 0.0f;
	float m_fps = 0.0f;

	uint64_t m_frameCount = 0;
};