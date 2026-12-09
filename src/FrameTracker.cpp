#include "FrameTracker.h"

FrameTracker::FrameTracker()
{
	m_frameStart = Clock::now();
}

void FrameTracker::BeginFrame()
{
	m_frameStart = Clock::now();
}

void FrameTracker::EndFrame()
{
	m_frameTime = std::chrono::duration<float>(Clock::now() - m_frameStart).count();

	if (m_frameTime > 0.0f)
	{
		m_fps = 1.0f / m_frameTime;
	}

	m_frameCount++;
}

void FrameTracker::LimitFPS(uint32_t targetFPS)
{
	if (targetFPS == 0)
		return;

	double targetFrameTime = 1.0 / static_cast<double>(targetFPS);

	double elapsed = std::chrono::duration<double>(
		Clock::now() - m_frameStart
	).count();

	if (elapsed < targetFrameTime)
	{
		std::this_thread::sleep_for(
			std::chrono::duration<double>(
				targetFrameTime - elapsed
			)
		);
	}
}

float FrameTracker::GetFrameTime() const
{
	return m_frameTime;
}

float FrameTracker::GetFPS() const
{
	return m_fps;
}

uint64_t FrameTracker::GetFrameCount() const
{
	return m_frameCount;
}