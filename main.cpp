#include <napi.h>
#include <windows.h>
#include <cmath>
#include "cpu.h"

double Round(double value) {
	return std::round(value * 100.0) / 100.0;
}

std::string GetArchitecture(WORD Architecture) {
	switch (Architecture) {
		case PROCESSOR_ARCHITECTURE_INTEL: {
			return "x86";
		}
		case PROCESSOR_ARCHITECTURE_ARM: {
			return "ARM";
		}
		case PROCESSOR_ARCHITECTURE_AMD64: {
			return "x64";
		}
		case PROCESSOR_ARCHITECTURE_ARM64: {
			return "ARM64";
		}
		default: {
			return "unknown";
		}
	}
}

Napi::String Hello(const Napi::CallbackInfo& info) {
	Napi::Env env = info.Env();
	return Napi::String::New(env, "idi nahui");
}

Napi::Object GetRam(const Napi::CallbackInfo& info) {
	Napi::Env env = info.Env();
	MEMORYSTATUSEX memory{};

	memory.dwLength = sizeof(memory);

	if (!GlobalMemoryStatusEx(&memory)) {
		throw Napi::Error::New(env, "Fail");
	}

	Napi::Object result = Napi::Object::New(env);

	constexpr double GiB = 1024.0 * 1024.0 * 1024.0;

	result.Set("load", memory.dwMemoryLoad);
	result.Set("available", Round(memory.ullAvailPhys / GiB));
	result.Set("total", Round(memory.ullTotalPhys / GiB));
	result.Set("used", Round((memory.ullTotalPhys - memory.ullAvailPhys) / GiB));

	return result;
}

Napi::Object GetCPU(const Napi::CallbackInfo& info) {
	Napi::Env env = info.Env();

	SYSTEM_INFO sysInfo{};

	GetSystemInfo(&sysInfo);

	Napi::Object result = Napi::Object::New(env);

	std::wstring cpuName = GetCPUName();

	std::u16string name(cpuName.begin(), cpuName.end());

	double usage = GetCPUUsage();

	result.Set("name", Napi::String::New(env, name));
	result.Set("usage", Round(usage));
	result.Set("numberOfProcessors", sysInfo.dwNumberOfProcessors);
	result.Set("architecture", GetArchitecture(sysInfo.wProcessorArchitecture));
	result.Set("pageSize", sysInfo.dwPageSize);
	result.Set("revision", sysInfo.wProcessorRevision);
	result.Set("level", sysInfo.wProcessorLevel);

	return result;
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
	exports.Set("hello", Napi::Function::New(env, Hello));
	exports.Set("getRam", Napi::Function::New(env, GetRam));
	exports.Set("getCPU", Napi::Function::New(env, GetCPU));
	return exports;
}

NODE_API_MODULE(monitor, Init);