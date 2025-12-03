#include <Windows.h>
#include <iostream>

using namespace std;

int main() {

	while (true) {
		system("title SCHEMAWARE.net");
		system("color 6");

		HWND hwnd = FindWindow(NULL, "Grand Theft Auto V");
		if (hwnd != NULL) {
			cout << "\n GTA V is running!" << std::endl;
		}
		else {
			cout << "\n GTA V is not running." << std::endl;
		}

		DWORD pid;
		GetWindowThreadProcessId(hwnd, &pid);

		HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);

		if (!hProc) {
			cout << "Failed to open process." << std::endl;
			return 1;
		}

		uintptr_t offsetGTA = 0x12345;//precisa mudar, chefe 👍

		DWORD ValorDoCabaAtual;
		DWORD ValorDoCaba;

		BOOL dinheiro = ReadProcessMemory(hProc, (LPCVOID)offsetGTA, &ValorDoCabaAtual, sizeof(ValorDoCabaAtual), NULL);

		cout << "\n Valor atual: " << ValorDoCabaAtual;


		cout << "\n Digite o valor desejado: ";
		cin >> ValorDoCaba;


		BOOL sucesso = WriteProcessMemory(hProc, (LPVOID)offsetGTA, &ValorDoCaba, sizeof(ValorDoCaba), NULL);


		if (!sucesso) {
			cout << "Failed to write memory." << std::endl;
			CloseHandle(hProc);
			return 1;
		}

		CloseHandle(hProc);
		system("cls");
	}

	return 0;
}