#pragma once
#include <windows.h>

#include <cstdint>

// The launcher's look: one window drawn by us over the game's two dialogs (106 PLAY / SETTINGS / QUIT, 108 settings), whose controls stay
// underneath, hidden, and do the work as before. Works the same by controller, keyboard and mouse.
namespace launcherskin {
enum class Page { Start, Settings };
void Attach(HWND dlg, Page page);
bool Pad(HWND dlg, uint32_t pressed);   // gamepad::Button bits; false = this dialog has no skin
void Refresh(HWND dlg);                 // the device in use changed
const wchar_t* Face();            // the font's name
void Focus(HWND dlg);
}  // namespace launcherskin
