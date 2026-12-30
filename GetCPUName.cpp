#include <string>
#include <windows.h>
#include "cpu.h"

std::wstring GetCPUName() {
	HKEY hkey = nullptr;
	wchar_t cpuName[256]{};
	DWORD bufferSize = sizeof(cpuName);

	LPCWSTR path = L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0";
	LPCWSTR valueName = L"ProcessorNameString";

	LSTATUS result;

	result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &hkey);

	if (result != ERROR_SUCCESS) {
		return L"Unknown CPU";
	}

	result = RegGetValueW(
		hkey,
		nullptr,
		valueName,
		RRF_RT_REG_SZ,
		nullptr,
		cpuName,
		&bufferSize
	);

	RegCloseKey(hkey);

	if (result != ERROR_SUCCESS) {
		return L"Unknown CPU";
	}

	return std::wstring(cpuName);
}