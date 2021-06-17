#include <windows.h>
#include <iostream>
#include <string>
#include "driver.h"
#include "kdmapper/kdmapper.hpp"
#include "xorstr.hpp"

#pragma comment(lib, "version.lib")


#include <iostream>
#include <windows.h>
#include <string>
#include <random>
#include <wininet.h>
#include <fstream>
#include <cstdio>
#include <stdlib.h>  
#include <gdiplus.h>
#include <Winternl.h>
#include <Iphlpapi.h>
#include <winnt.h>
#include <tlhelp32.h>
#include <time.h>
#include <vector>
#include <debugapi.h>
#include <shlwapi.h>
#include <conio.h>
#include <CommCtrl.h>
#include <mmsystem.h>
#include <tchar.h>
#include <comdef.h>
#include "print.h"




#pragma comment(lib, "urlmon.lib")
#pragma warning(disable : 2001)

# if defined(_MSC_VER)
# ifndef _CRT_SECURE_NO_DEPRECATE
# define _CRT_SECURE_NO_DEPRECATE (1)
# endif
# pragma warning(disable : 4996)
# endif

using namespace std;



std::string pastedshit(size_t length)
{
	auto randchar = []() -> char
	{
		const char charset[] =
			"0123456789"
			"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			"abcdefghijklmnopqrstuvwxyz";
		const size_t max_index = (sizeof(charset) - 1);
		return charset[rand() % max_index];
	};
	std::string str(length, 0);
	std::generate_n(str.begin(), length, randchar);
	return str;
}

void randomtitleshit(char* sStr, unsigned int iLen)
{

	char Syms[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
	unsigned int Ind = 0;
	srand(time(NULL) + rand());
	while (Ind < iLen)
	{
		sStr[Ind++] = Syms[rand() % 62];
	}
	sStr[iLen] = '\0';

}


void EnableDebugPriv()
{
	HANDLE hToken;
	LUID luid;
	TOKEN_PRIVILEGES tkp;

	OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken);

	LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &luid);

	tkp.PrivilegeCount = 1;
	tkp.Privileges[0].Luid = luid;
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	AdjustTokenPrivileges(hToken, false, &tkp, sizeof(tkp), NULL, NULL);

	CloseHandle(hToken);
}



void checkprivileges() { /// check admin

	bool IsRunningAsAdmin = false;

	BOOL fRet = FALSE;
	HANDLE hToken = NULL;
	if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
		TOKEN_ELEVATION Elevation;
		DWORD cbSize = sizeof(TOKEN_ELEVATION);
		if (GetTokenInformation(hToken, TokenElevation, &Elevation, sizeof(Elevation), &cbSize)) {
			fRet = Elevation.TokenIsElevated;
		}
	}
	if (hToken) {
		CloseHandle(hToken);
	}
	IsRunningAsAdmin = fRet;

	if (!IsRunningAsAdmin) {

		int msgboxID = MessageBoxA(
			NULL,
			(LPCSTR)"please, run as admin.",
			(LPCSTR)"XkdKLEQsHA9tUbzA",
			MB_OK
		);
		exit(-1);


	}
}

//ioctl codes for the driver
//https://media.discordapp.net/attachments/772876827562606593/773471546282082314/unknown.png
#define init CTL_CODE(FILE_DEVICE_UNKNOWN, 0x69, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define nullspoof CTL_CODE(FILE_DEVICE_UNKNOWN, 0x213, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define randomserialspoofreq CTL_CODE(FILE_DEVICE_UNKNOWN, 0x428, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define customserial CTL_CODE(FILE_DEVICE_UNKNOWN, 0x492, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define randomserial CTL_CODE(FILE_DEVICE_UNKNOWN, 0x920, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

struct YATZU_TEST
{
	CONST CHAR* SERIAL;
};



int main()
{
	constexpr int length = 15;
	const auto characters = TEXT("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");
	TCHAR title[length + 1]{};

	for (int j = 0; j != length; j++)
	{
		title[j] += characters[rand() % 62];
	}
	system("Color 0A");

	SetConsoleTitle(title);





	print::set_warning(("\n Starting . . . \n"));
	Sleep(600);
	print::set_warning(("\n YATZU#0001 on DISCORD ! \n"));
	Sleep(500);
	print::set_warning(("\n Ready!\n"));
	Sleep(300);

	float progress = 0.0;
	while (progress < 1.0) {
		int barWidth = 70;

		std::cout << "[";
		int pos = barWidth * progress;
		for (int i = 0; i < barWidth; ++i) {
			if (i < pos) std::cout << "=";
			else if (i == pos) std::cout << ">";
			else std::cout << " ";
		}
		std::cout << "] " << int(progress * 100.0) << " %\r";
		std::cout.flush();

		progress += 0.16; // for demonstration only
	}
	std::cout << std::endl;



	Sleep(10000);


	DWORD byteret = 0;
	int type = 0;
	std::string serial = "";
	YATZU_TEST in;

	//unload and delete intel driver
	service::StopAndRemove(E("iqvw64e.sys"));
	system(E("del /f /q C:\\Users\\%username%\\AppData\\Local\\Temp\\iqvw64e.sys"));
	system(E("cls"));

	//write hwrwdrv.sys because driver hooks into its ioctl shit
	std::ofstream hwrwdrv(E("C:\\Nigger.sys"), std::ios::binary);
	hwrwdrv.write((const char*)driver_hwrwdrv, sizeof(driver_hwrwdrv) );
	hwrwdrv.close();

	//start hwrwdrv.sys
	if (!service::RegisterAndStart(E("C:\\Nigger.sys")))
	{
		print::set_warning(("\n  Driver Is Already Mounted, Or Your AV is blocking. If this isn't your first start, please you must disable AV\n"));
	}

	//start intel driver
	HANDLE iqvw64e_device_handle = intel_driver::Load();
	if (!iqvw64e_device_handle || iqvw64e_device_handle == INVALID_HANDLE_VALUE)
	{
		//error
		MessageBoxA(0, E("Intel Vulner Driver Failed To Load!"), E("Fatal Error , contact YATZU#0001 on discord."), MB_ICONERROR);
		//exit
		exit(1);
	}

	//map cheating.win driver
	if (!kdmapper::MapDriver(iqvw64e_device_handle))
	{
		print::set_warning(("\n  Failed to map driver, contact YATZU#0001 \n"));
		intel_driver::Unload(iqvw64e_device_handle);
		return -1;
	}

	//unload intel driver
	intel_driver::Unload(iqvw64e_device_handle);

	//create handle to disk
	HANDLE drv_handle = CreateFileW(E(L"\\\\.\\PhysicalDrive0"), GENERIC_ALL, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
	
	//check if handle is invalid
	if (drv_handle == INVALID_HANDLE_VALUE)
	{
		//error
		MessageBoxA(0, E("disk driver handle invalid. run as administrator"), E("Fatal Error , contact YATZU#0001 on discord."), MB_ICONERROR);
		//exit
		exit(1);
	}

	//init
	DeviceIoControl(drv_handle, init, 0, 0, 0, 0, &byteret, 0);

	A:

	std::cout << R"(
              _               _  _    ___   ___   ___  _ 
  _   _  __ _| |_ _____   _ _| || |_ / _ \ / _ \ / _ \/ |
 | | | |/ _` | __|_  / | | |_  ..  _| | | | | | | | | | |
 | |_| | (_| | |_ / /| |_| |_      _| |_| | |_| | |_| | |
  \__, |\__,_|\__/___|\__,_| |_||_|  \___/ \___/ \___/|_|
  |___/                                                  
)" << '\n';
                   
	print::set_ok(("\n  [1] NULL your serials ( empty )\n"));
	Sleep(300);
	print::set_warning(("\n  [2] Randomize Everytime You Check \n"));
	Sleep(300);
	print::set_warning(("\n  [3] Use Custom Serials\n"));
	Sleep(300);
	print::set_warning(("\n  [4] Randomize Serials\n"));
	Sleep(300);

	//set the type to 0
	type = 0;

	//get user input
	std::cin >> type;

	//stop using if statements for everything retards.
	switch (type)
	{
	case 1:
		DeviceIoControl(drv_handle, nullspoof, 0, 0, 0, 0, &byteret, 0);
		break;
	case 2:
		DeviceIoControl(drv_handle, randomserialspoofreq, 0, 0, 0, 0, &byteret, 0);
		break;
	case 3:
		std::cout << E("[+] YATZU#0001 , Enter Your Serials : ");
		std::cin >> serial;
		in.SERIAL = serial.c_str();
 		DeviceIoControl(drv_handle, customserial, &in, sizeof(in), 0, 0, &byteret, 0);
		break;
	case 4:
		DeviceIoControl(drv_handle, randomserial, 0, 0, 0, 0, &byteret, 0);
		break;
	default:
		system(E("cls"));
		goto A;
		break;
	}
	
	//forgot to close handle lmfao
	CloseHandle(drv_handle);

	std::cout << E("\n\nYATZU#0001 : Done, Go Check Your Serials.") << std::endl;
	
	Sleep(5000);
	exit(0);
}



void rndmTitle() {
	constexpr int length = 15;
	const auto characters = TEXT("abcdefghi9182345jklmnopqrstuv211935960473wxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890");
	TCHAR title[length + 1]{};

	for (int j = 0; j != length; j++)
	{
		title[j] += characters[rand() % 80];
	}

	
}