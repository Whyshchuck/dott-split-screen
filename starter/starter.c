/* Starts Day of the Tentacle for two players at one screen: two copies of
 * the game (see scummvm/engines/scumm/coop.h), shown in one window. */
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>
#include <wctype.h>

/* As it is given out: the game goes into the folder "game" next to the
 * program. (LOCAL_EN and POLISH are the author's own two installations, one
 * for each version of the game; a version cannot load the other's saved
 * games, so each keeps its own.) */
#if defined(POLISH)
#define GAME L"..\\dott_talkie\\dott"
#define GAME_FILE L"game-path-pl.txt"
#define SAVES L"zapisy-pl"
#define P1 L"gracz1"
#define P2 L"gracz2"
#define TITLE L"Day of the Tentacle (PL) \x2014 two players"
#elif defined(LOCAL_EN)
#define GAME L"..\\Dott\\DOTT"
#define GAME_FILE L"game-path-en.txt"
#define SAVES L"zapisy-en"
#define P1 L"gracz1"
#define P2 L"gracz2"
#define TITLE L"Day of the Tentacle \x2014 two players"
#else
#define GAME L"game"
#define GAME_FILE L"game-path.txt"
#define SAVES L"saves"
#define P1 L"player1"
#define P2 L"player2"
#define TITLE L"Day of the Tentacle \x2014 two players"
#endif

static wchar_t dir[MAX_PATH];

static int exists(const wchar_t *path) {
	return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static int start(const wchar_t *exe, const wchar_t *player, const wchar_t *mode, const wchar_t *kid, const wchar_t *game, int load) {
	wchar_t cmd[4096], slot[32];
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	slot[0] = 0;
	if (load >= 0)
		swprintf(slot, 32, L"-x %d ", load);
	SetEnvironmentVariableW(L"SCUMMVM_COOP", mode);
	SetEnvironmentVariableW(L"SCUMMVM_COOP_KID", kid);
	swprintf(cmd, 4096, L"\"%ls\" -c \"%ls%ls\\scummvm.ini\" --savepath=\"%ls%ls\" -l \"%ls%ls\\scummvm.log\" -d0 -F -n --aspect-ratio %ls-p \"%ls\" tentacle",
		exe, dir, player, dir, player, dir, player, slot, game);
	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);
	if (!CreateProcessW(exe, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, dir, &si, &pi))
		return 0;
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	return 1;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR args, int show) {
	wchar_t exe[MAX_PATH], game[MAX_PATH], path[MAX_PATH], icon[MAX_PATH];
	const wchar_t *title = TITLE;
	int load = -1;
	FILE *f;

	GetModuleFileNameW(NULL, dir, MAX_PATH);
	*(wcsrchr(dir, L'\\') + 1) = 0;
	swprintf(exe, MAX_PATH, L"%lsprogram\\scummvm.exe", dir);

	/* The game: next to this folder, unless game-path.txt says otherwise. */
	swprintf(game, MAX_PATH, L"%ls" GAME, dir);
	swprintf(path, MAX_PATH, L"%ls" GAME_FILE, dir);
	f = _wfopen(path, L"rt, ccs=UTF-8");
	if (f) {
		if (fgetws(path, MAX_PATH, f)) {
			path[wcscspn(path, L"\r\n")] = 0;
			if (path[0])
				wcscpy(game, path);
		}
		fclose(f);
	}
	GetFullPathNameW(game, MAX_PATH, path, NULL);
	wcscpy(game, path);

	swprintf(path, MAX_PATH, L"%ls\\TENTACLE.000", game);
	if (!exists(path)) {
		/* (Somebody copied the game's whole folder into ours.) */
		WIN32_FIND_DATAW fd;
		HANDLE h;
		swprintf(path, MAX_PATH, L"%ls\\*", game);
		h = FindFirstFileW(path, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			do {
				if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != L'.') {
					swprintf(path, MAX_PATH, L"%ls\\%ls\\TENTACLE.000", game, fd.cFileName);
					if (exists(path)) {
						swprintf(path, MAX_PATH, L"%ls\\%ls", game, fd.cFileName);
						wcscpy(game, path);
						break;
					}
				}
			} while (FindNextFileW(h, &fd));
			FindClose(h);
		}
		swprintf(path, MAX_PATH, L"%ls\\TENTACLE.000", game);
	}
	if (!exists(exe) || !exists(path)) {
		wchar_t msg[1024];
		swprintf(msg, 1024, exists(exe) ? L"Day of the Tentacle was not found in\n%ls\n\nCopy your own copy of the game there (the files TENTACLE.000, TENTACLE.001 and MONSTER.SOU) and start again.\n\nIf you would rather leave the game where it is, put the path to it into " GAME_FILE L"." : L"The program is missing:\n%ls", exists(exe) ? game : exe);
		MessageBoxW(NULL, msg, title, MB_ICONWARNING);
		return 1;
	}

	/* The game saved last, if there is one. */
	{
		WIN32_FIND_DATAW fd;
		HANDLE h;
		FILETIME newest = { 0, 0 };
		swprintf(path, MAX_PATH, L"%ls" SAVES L"\\" P1 L"\\tentacle.s??", dir);
		h = FindFirstFileW(path, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			do {
				const wchar_t *ext = wcsrchr(fd.cFileName, L'.');
				if (ext && ext[1] == L's' && iswdigit(ext[2]) && iswdigit(ext[3]) && !(ext[2] == L'9' && ext[3] == L'8') && CompareFileTime(&fd.ftLastWriteTime, &newest) > 0) {
					newest = fd.ftLastWriteTime;
					load = (ext[2] - L'0') * 10 + (ext[3] - L'0');
				}
			} while (FindNextFileW(h, &fd));
			FindClose(h);
		}
	}
	if (load >= 0) {
		int answer = MessageBoxW(NULL, L"Continue the game you saved last?\n\nYes \x2013 continue\nNo \x2013 start from the beginning", title, MB_YESNOCANCEL | MB_ICONQUESTION);
		if (answer == IDCANCEL)
			return 0;
		if (answer != IDYES)
			load = -1;
	}

	swprintf(icon, MAX_PATH, L"%ls\\DOTT.ICO", game);
	SetEnvironmentVariableW(L"SCUMMVM_COOP_ICON", icon);
	SetEnvironmentVariableW(L"SCUMMVM_COOP_PORT", L"18474");
	SetEnvironmentVariableW(L"SCUMMVM_COOP_SPLIT", L"1");
	/* The games' own windows open out of sight; they are shown inside one. */
	SetEnvironmentVariableW(L"SDL_VIDEO_WINDOW_POS", L"-8000,-8000");
	swprintf(path, MAX_PATH, L"%ls" SAVES, dir);
	CreateDirectoryW(path, NULL);
	swprintf(path, MAX_PATH, L"%ls" SAVES L"\\" P1, dir);
	CreateDirectoryW(path, NULL);
	swprintf(path, MAX_PATH, L"%ls" SAVES L"\\" P2, dir);
	CreateDirectoryW(path, NULL);

	if (!start(exe, SAVES L"\\" P1, L"host", L"1", game, load)) {
		MessageBoxW(NULL, L"The game could not be started.", title, MB_ICONWARNING);
		return 1;
	}
	Sleep(1500);
	start(exe, SAVES L"\\" P2, L"join", L"3", game, -1);
	return 0;
}
