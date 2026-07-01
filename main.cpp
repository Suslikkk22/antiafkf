#include <windows.h>

// Функция для безопасной записи в память игры
void WriteMemory(DWORD address, const void* value, int size) {
    DWORD oldProtect;
    // Снимаем защиту от записи с нужного участка памяти
    VirtualProtect((void*)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    // Записываем наши байты
    memcpy((void*)address, value, size);
    // Возвращаем исходную защиту
    VirtualProtect((void*)address, size, oldProtect, &oldProtect);
}

// Применение патчей Anti-AFK
void InitAntiAFK() {
    // Инструкция NOP (No Operation) - заставляет процессор ничего не делать
    BYTE nop5[5] = { 0x90, 0x90, 0x90, 0x90, 0x90 };
    BYTE nop6[6] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };

    // 1. Отключаем вызов функции паузы игры при потере фокуса (адрес 0x53EA88 для GTA SA 1.0 US)
    WriteMemory(0x53EA88, nop5, 5);

    // 2. Отключаем остановку рендера и зависание процесса при сворачивании (адрес 0x748A8D)
    WriteMemory(0x748A8D, nop6, 6);
}

// Точка входа в DLL (наш ASI плагин)
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule); // Оптимизация
        InitAntiAFK();                      // Вызываем наш патч при запуске
    }
    return TRUE;
}
