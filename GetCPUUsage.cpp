#include "cpu.h"
#include <windows.h>

ULONGLONG FileTimeToInt(const FILETIME& time) {
	ULARGE_INTEGER value{};

	value.LowPart = time.dwLowDateTime;
	value.HighPart = time.dwHighDateTime;

	return value.QuadPart;
}

double GetCPUUsage() {
	FILETIME idleTime{};
	FILETIME kernelTime{};
	FILETIME userTime{};

	if (!GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
		return -1.0;
	}

	ULONGLONG idle = FileTimeToInt(idleTime);
	ULONGLONG kernel = FileTimeToInt(kernelTime);
	ULONGLONG user = FileTimeToInt(userTime);

	static ULONGLONG prevIdle = 0;
	static ULONGLONG prevKernel = 0;
	static ULONGLONG prevUser = 0;

	static BOOL initialized = false;

	if (!initialized) {
		prevIdle = idle;
		prevKernel = kernel;
		prevUser = user;

		initialized = true;

		return -1.0;
	}

	ULONGLONG deltaIdle = idle - prevIdle;
	ULONGLONG deltaKernel = kernel - prevKernel;
	ULONGLONG deltaUser = user - prevUser;

	prevIdle = idle;
	prevKernel = kernel;
	prevUser = user;

	ULONGLONG totalTime = deltaKernel + deltaUser;

	if (totalTime == 0 || deltaIdle > totalTime) {
		return -1.0;
	}

	double usage = 100.0 * (totalTime - deltaIdle) / totalTime;

	return usage;
}