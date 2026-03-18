#include "stdafx.h"
#include "Client.h"
#include "CashShop.h"
#include "LoginField.h"
#include "Logger.h"
#include <string>
#include <algorithm>
#include <iterator>

int Client::m_nGameWidth = 1024;
int Client::m_nGameHeight = 768;
double Client::setDamageCap = 2140000000.0;
int nStatusBarY = Client::m_nGameHeight - 578;

#pragma region status bar
const DWORD dwStatusBarPosRetn = 0x008CFD5A;
__declspec(naked) void AdjustStatusBar() {
	__asm {
		push nStatusBarY
		push ebx // horizontal position; 0
		mov ecx, esi
		jmp dword ptr[dwStatusBarPosRetn]
	}
}
const DWORD dwStatusBarBackgroundPosRetn = 0x008D1F6A;
__declspec(naked) void AdjustStatusBarBG() {
	__asm {
		push nStatusBarY
		movsd
		push 0
		jmp dword ptr[dwStatusBarBackgroundPosRetn]
	}
}
const DWORD dwStatusBarInputPosRetn = 0x008D2185;
__declspec(naked) void AdjustStatusBarInput() {
	__asm {
		push nStatusBarY
		push edi
		lea ecx, [esi + 0x0CD0]
		jmp dword ptr[dwStatusBarInputPosRetn]
	}
}
#pragma endregion

const DWORD dwTranslateMessageRtn = 0x009E8092;
const DWORD dwTranslateMessageFix = 0x009E809F;
_declspec(naked) void ApplyCursorVectorPosScrollFix() {
	__asm {
		cmp eax, 0x20A // WM_MOUSEWHEEL
		mov edi, [ebp + 0x10]
		mov eax, [edi]
		je DontDraw
		jmp dword ptr[dwTranslateMessageRtn]
		DontDraw:
		jmp dword ptr[dwTranslateMessageFix]
	}
}

const DWORD dwCharacterHairSP = 0x005C958D;
const DWORD dwGetEquipDataPathRtn = 0x005C9505;
_declspec(naked) void ApplyHairRangeFix()
{
	__asm
	{
		cmp eax, 3
		jz fix_hair
		cmp eax, 4
		jz fix_hair
		cmp eax, 6
		jz fix_hair
		jmp original

		fix_hair:
		jmp dword ptr[dwCharacterHairSP]
		original:
		jmp dword ptr[dwGetEquipDataPathRtn]
	}
}

void Client::EnableNewIGCipher() {
	const int nCipherHash = m_nIGCipherHash;
	Memory::WriteInt(0x00A4A845 + 3, nCipherHash);
	Memory::WriteInt(0x00A4A8DA + 3, nCipherHash);
	Memory::WriteInt(0x00A4A9BF + 3, nCipherHash);
	Memory::WriteInt(0x00A4A942 + 3, nCipherHash);
	Memory::WriteInt(0x00A4A9F7 + 3, nCipherHash);
}

void Client::UpdateResolution() {
	nStatusBarY = m_nGameHeight - 578;

	LoginField::UpdateResolution();
	CashShop::UpdateResolution(m_nGameWidth, m_nGameHeight);

	Memory::CodeCave(AdjustStatusBar, 0x008CFD55, 5);
	Memory::CodeCave(AdjustStatusBarBG, 0x008D1F65, 5);
	Memory::CodeCave(AdjustStatusBarInput, 0x008D217C, 9);

	Memory::WriteInt(0x009F7B1D + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x009F7B23 + 1, m_nGameWidth);	//push 800 ; CWvsApp::InitializeGr2D
	Memory::WriteInt(0x0059A15D + 2, floor(-m_nGameHeight / 2));//push -300
	Memory::WriteInt(0x0059A169 + 2, floor(-m_nGameWidth / 2));	//push -400 ; CInputSystem::SetCursorVectorPos
	Memory::WriteInt(0x0059AC22 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x0059AC09 + 1, m_nGameWidth);	//mov ecx,800 ; CInputSystem::UpdateMouse
	Memory::WriteInt(0x0059A8B1 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x0059A898 + 1, m_nGameWidth);	//mov eax,800 ; CInputSystem::SetCursorPos
	Memory::WriteInt(0x009DFCF0 + 3, m_nGameHeight);//lea eax,[esi+eax-600]
	Memory::WriteInt(0x009DFE68 + 3, m_nGameWidth);	//lea eax,[ecx+eax-800]
	Memory::WriteInt(0x009E2E85 + 1, floor(-m_nGameHeight / 2));	//push -300
	Memory::WriteInt(0x009E2E8B + 1, floor(-m_nGameWidth / 2));	//push -400 ;

	Memory::WriteInt(0x008F32DF + 1, m_nGameHeight); //mov eax,599 ; CUIToolTip::MakeLayer
	Memory::WriteInt(0x008F32CC + 1, m_nGameWidth); //mov eax,799 ; CUIToolTip::MakeLayer

	Memory::WriteInt(0x007B2EA0 + 3, -m_nGameWidth + 6); //lea eax,[eax+ecx-797] ; CTemporaryStatView::ShowToolTip
	Memory::WriteInt(0x007B3087 + 3, -m_nGameWidth + 6); //lea eax,[eax+ecx-797] ; CTemporaryStatView::FindIcon
	Memory::WriteInt(0x007B2C97 + 2, m_nGameHeight / 2 - 23);	//sub ebx,277 ; Skill icon buff y-pos
	Memory::WriteInt(0x007B2CB5 + 3, m_nGameWidth / 2 - 3);	//lea eax,[eax+esi+397] ; Skill icon buff x-pos
	Memory::WriteInt(0x007B2DA0 + 2, m_nGameHeight / 2 - 23);	//sub ebx,277 ; Skill icon cooltime y-pos
	Memory::WriteInt(0x007B2DBE + 3, m_nGameWidth / 2 - 3);	//lea eax,[eax+esi+397] ; Skill icon cooltime x-pos

	// Quickslot resolution patches - Merogie values (expanded quickslot bar)
	Memory::WriteInt(0x008D1793 + 1, m_nGameHeight + 1);//add eax,533
	Memory::WriteInt(0x008DF782 + 2, m_nGameHeight + 1);//add esi,533
	Memory::WriteInt(0x008D179A + 1, 798); //push 647 //hd800 (Merogie)
	Memory::WriteInt(0x008DF7F8 + 1, 798); //push 647 //hd800 (Merogie)
	Memory::WriteInt(0x008DE8EE + 2, (600 - m_nGameHeight) / 2 - 427); //lea edi,[eax-427] (Merogie)
	Memory::WriteInt(0x008DE8E5 + 2, -798); //lea ebx,[eax-647] (Merogie)
	// [Legacy Ezorsia values - uncomment to revert]
	//Memory::WriteInt(0x008D179A + 1, 799); //push 647
	//Memory::WriteInt(0x008DF7F8 + 1, 799); //push 647
	//Memory::WriteInt(0x008DE8EE + 2, (-m_nGameWidth + 32) / 2); //lea edi,[eax-647]
	//Memory::WriteInt(0x008DE8E5 + 2, -m_nGameWidth + 228); //lea ebx,[eax-427]

	Memory::WriteInt(0x0043717B + 1, m_nGameHeight);//mov edi,600
	Memory::WriteInt(0x00437181 + 1, m_nGameWidth);	//mov esi,800 ; CreateWnd
	Memory::WriteInt(0x0053808B + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x00538091 + 1, m_nGameWidth);	//push 800 ; RelMove?
	Memory::WriteInt(0x004CC160 + 1, m_nGameWidth);	//mov [ebp-16],800 ; CreateWnd
	Memory::WriteInt(0x004CC2C5 + 2, m_nGameHeight);//cmp ecx,600
	Memory::WriteInt(0x004CC2B0 + 1, m_nGameWidth);	//mov eax,800 ; CreateWnd
	Memory::WriteInt(0x004D59B2 + 1, m_nGameHeight);//mov eax,800
	Memory::WriteInt(0x004D599D + 1, m_nGameWidth);	//mov eax,800 ; CreateWnd
	Memory::WriteInt(0x0085F36C + 2, m_nGameWidth);	//cmp edx,800
	Memory::WriteInt(0x0085F374 + 1, m_nGameWidth - 80);	//mov ecx,720 ; CreateDlg
	Memory::WriteInt(0x008EBC58 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x008EBC3C + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x009966B5 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x009966CA + 2, m_nGameWidth);	//cmp edi,800
	Memory::WriteInt(0x009966D2 + 1, m_nGameWidth - 100);	//mov edx,700 ; CreateDlg
	Memory::WriteInt(0x009A3E7F + 1, m_nGameHeight);//mov edx,600
	Memory::WriteInt(0x009A3E72 + 1, m_nGameWidth);	//mov edx,800 ; CreateDlg
	Memory::WriteInt(0x0045B898 + 1, m_nGameHeight - 25);	//push 575
	Memory::WriteInt(0x0045B97E + 1, m_nGameWidth);	//push 800 ; RelMove?
	Memory::WriteInt(0x004D9BD1 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x004D9C37 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x005386F0 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x005386F5 + 1, m_nGameWidth);	//push 800 ; CField::DrawFearEffect
	Memory::WriteInt(0x0055B808 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0055B80D + 1, m_nGameWidth);	//mov edi,800
	Memory::WriteInt(0x0055B884 + 1, m_nGameWidth);	//push 600 ; RelMove?
	Memory::WriteInt(0x007E15BE + 1, m_nGameWidth);	//push 800 ; CreateWnd
	Memory::WriteInt(0x007E16B9 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x007E16BE + 1, m_nGameWidth);	//push 800 ; CWnd::GetCanvas
	Memory::WriteInt(0x008AA266 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x008AA26B + 1, m_nGameWidth);	//push 800 ; CreateWnd
	Memory::WriteInt(0x009F6E99 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x009F6EA0 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x005A8B46 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005A8B56 + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005A9B42 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005A9B52 + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005AADAA + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005AADBA + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005ABC65 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005ABC75 + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005ACB29 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005ACB39 + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005C187E + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005C188E + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x005C2D62 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x005C2D72 + 1, m_nGameWidth);	//mov eax,800 ; RelMove?
	Memory::WriteInt(0x007CF48F + 1, m_nGameHeight);//mov eax,600 ; 
	Memory::WriteInt(0x007CF49D + 1, m_nGameWidth);	//mov eax,800 ; IWzVector2D::RelMove
	Memory::WriteInt(0x008A12F4 + 1, m_nGameHeight);//mov eax,600 ; 
	Memory::WriteInt(0x008A1302 + 1, m_nGameWidth);	//mov eax,800 ; IWzVector2D::RelMove
	Memory::WriteInt(0x0062FC4A + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0062FC4F + 1, m_nGameWidth);	//push 800 ; IWzGr2DLayer::Getcanvas
	Memory::WriteInt(0x0062FE63 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0062FE68 + 1, m_nGameWidth);	//push 800 ; IWzGr2DLayer::Getcanvas
	Memory::WriteInt(0x007F257E + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x007F258F + 1, m_nGameWidth);	//push 800 ; CWnd::CreateWnd
	Memory::WriteInt(0x0062F9C6 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0062F9CB + 1, m_nGameWidth);	//push 800; (UI/Logo/Wizet)
	Memory::WriteInt(0x0062F104 + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x0062F109 + 1, m_nGameWidth);	//mov eax,800 ; Rectangle
	Memory::WriteInt(0x006406D5 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x006406C3 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x0064050A + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x006404F8 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x00640618 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x00640690 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x0064061D + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x0064064B + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x00640606 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x0064067E + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x00640639 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x0064043E + 1, floor(m_nGameWidth / 2));	//mov edi,400
	Memory::WriteInt(0x00640443 + 1, floor(m_nGameHeight / 2));	//mov esi,300
	Memory::WriteInt(0x00640626 + 1, floor(m_nGameWidth / 2));	//add eax,400 ; bunch of modulus stuff
	Memory::WriteInt(0x00641A19 + 3, m_nGameHeight);//mov [ebp+28],600
	Memory::WriteInt(0x00641A12 + 3, m_nGameWidth);	//mov [ebp+32],800 ; idk
	Memory::WriteInt(0x00641B38 + 3, m_nGameHeight);//mov [ebp-32],600
	Memory::WriteInt(0x00641B2E + 3, m_nGameWidth);	//mov [ebp-36],800 ; CAnimationDisplayer::SetCenterOrigin
	Memory::WriteInt(0x0046B85C + 1, m_nGameHeight);//mov eax,600
	Memory::WriteInt(0x0046B86A + 1, m_nGameWidth);	//mov eax,800 ; IWzVector2D::RelMove
	Memory::WriteInt(0x009994D8 + 1, m_nGameHeight);//mov ecx,600
	Memory::WriteInt(0x009994ED + 2, m_nGameWidth);	//cmp edi,800
	Memory::WriteInt(0x009994F5 + 1, m_nGameWidth - 100);	//mov edx,700 ; CreateDlg
	Memory::WriteInt(0x00641FC8 + 1, floor(m_nGameHeight / 2));	//add eax,300  ; VRRight
	Memory::WriteInt(0x0064208F + 1, floor(m_nGameHeight / 2));	//sub eax,300
	Memory::WriteInt(0x00641F61 + 1, floor(m_nGameWidth / 2));	//mov ebc,400 ;  VRTop
	Memory::WriteInt(0x006CD842 + 1, floor(m_nGameWidth / 2));	//push 400 ; RelMove?
	Memory::WriteInt(0x0059A0A2 + 6, floor(m_nGameHeight / 2));	//mov [ebx+2364],300 ; CMapLoadable::RestoreViewRange
	Memory::WriteInt(0x0059A09C + 2, floor(m_nGameWidth / 2));	//mov [esi],400	; CInputSystem::LoadCursorState
	Memory::WriteInt(0x0080546C + 1, m_nGameHeight);//mov edi,600
	Memory::WriteInt(0x00805459 + 1, m_nGameWidth);	//mov edx,800 ; CUIEventAlarm::CreateEventAlarm
	Memory::WriteInt(0x008CFD4B + 1, m_nGameHeight - 22);	//push 578
	Memory::WriteInt(0x008CFD50 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x0053836D + 1, floor(-m_nGameHeight / 2));//push -300
	Memory::WriteInt(0x00538373 + 1, floor(-m_nGameWidth / 2));	//push -400	; RelMove?
	Memory::WriteInt(0x0055BB2F + 1, floor(-m_nGameHeight / 2));//push -300
	Memory::WriteInt(0x0055BB35 + 1, floor(-m_nGameWidth / 2));	//push -400 ; RelMove?
	Memory::WriteInt(0x005F481E + 1, floor(-m_nGameHeight / 2));//push -300
	Memory::WriteInt(0x005F4824 + 1, floor(-m_nGameWidth / 2));	//push -400 ; RelMove?
	Memory::WriteInt(0x004372B1 + 1, floor(-m_nGameHeight / 2));//push -300
	Memory::WriteInt(0x004372B6 + 1, floor(-m_nGameWidth / 2));	//push -400 ; RelMove?
	Memory::WriteInt(0x006CE3AB + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x007E1CB7 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x008D82F5 + 1, m_nGameHeight - 22);	//push 578
	Memory::WriteInt(0x008D82FA + 1, m_nGameWidth);	//push 800 ; CreateWnd?
	Memory::WriteInt(0x00935870 + 1, floor(m_nGameHeight / 2));	//push 300
	Memory::WriteInt(0x0093586B + 1, m_nGameWidth);	// push 800 ; RelMove? (Skills)
	Memory::WriteInt(0x009DFD5C + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x009DFED2 + 1, m_nGameHeight);//mov ecx,600	; IWzVector2D::RelMove
	Memory::WriteInt(0x009F6ADD + 1, floor(m_nGameHeight / 2)); //push 300 ; MapleStoryClass
	Memory::WriteInt(0x006D50D8 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0074BAA9 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0074B951 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0074B4A2 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0074B3B7 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x006421B3 + 1, m_nGameHeight);//push 600 ; CSoundMan::PlayBGM
	Memory::WriteInt(0x0060411C + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x005E3FA0 + 1, m_nGameHeight);//push 600
	Memory::WriteInt(0x0059EB49 + 1, m_nGameHeight);//push 600 ; CSoundMan::PlayBGM
	Memory::WriteInt(0x008D247B + 1, m_nGameHeight - 33);	//push 567 ; IWzVector2D::RelMove
	Memory::WriteInt(0x008DEB93 + 1, m_nGameHeight - 20);	//push 580
	Memory::WriteInt(0x008DEE2F + 1, m_nGameHeight - 20);	//push 580
	Memory::WriteInt(0x008D2765 + 1, m_nGameHeight - 19);	//push 581
	Memory::WriteInt(0x008D29B4 + 1, m_nGameHeight - 19);	//push 581
	Memory::WriteInt(0x008D8BFE + 1, m_nGameHeight - 19);	//push 581
	Memory::WriteInt(0x008D937E + 1, m_nGameHeight - 19);	//push 581
	Memory::WriteInt(0x008D9AC9 + 1, m_nGameHeight - 19);	//push  
	Memory::WriteInt(0x008D1D50 + 1, m_nGameHeight - 22);	//push 578
	Memory::WriteInt(0x008D1D55 + 1, m_nGameWidth);	//push 800
	Memory::WriteInt(0x008D1FF4 + 1, m_nGameHeight - 22);	//push 578
	Memory::WriteInt(0x008D1FF9 + 1, m_nGameWidth);	//push 800 ; CUIStatusBar
	Memory::WriteInt(0x0062F5DF + 1, m_nGameHeight);	//push 600
	Memory::WriteInt(0x0062F5E4 + 1, m_nGameWidth);	//push 800 ; (UI/Logo/Nexon)
	Memory::WriteInt(0x004EDB89 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x004EDB78 + 1, m_nGameHeight);	//mov ecx,600 ; CreateWnd
	Memory::WriteInt(0x004EDABF + 1, m_nGameHeight); 	//mov eax,600 ; CDialog::CreateDlg_0
	Memory::WriteInt(0x004EDAD8 + 1, m_nGameWidth);	//mov ecx,800
	Memory::WriteInt(0x009F7079, m_nGameHeight);		// dd 600
	Memory::WriteInt(0x009F707E, m_nGameWidth);		// dd 800
	Memory::WriteInt(0x00BE2738, floor(m_nGameWidth / 2));	// dd 400 ; CUIEventAlarm__CreateEventAlarm
	Memory::WriteInt(0x00BE2DF4, floor(m_nGameHeight / 2));	// dd 300
	Memory::WriteInt(0x00BE2DF0, floor(m_nGameWidth / 2));	// dd 400 ; CUtilDlgEx__CreateUtilDlgEx
	Memory::WriteInt(0x00640656 + 2, floor(-m_nGameWidth / 2));	//add edi,-400 ;
	Memory::WriteInt(0x00641048 + 1, floor(-m_nGameHeight / 2));	//mov esi,-300
	Memory::WriteInt(0x00641050 + 1, floor(-m_nGameWidth / 2));	//mov esi,-400 ;
	Memory::WriteInt(0x006CE4C6 + 1, floor(-m_nGameWidth / 2));	//push -400 ;
	Memory::WriteInt(0x005F64DE + 1, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x0093519A + 1, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x00954433 + 1, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x00981555 + 1, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x00981F7A + 2, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x00A448B0 + 2, floor(-m_nGameHeight / 2));	//push -300 ; CWvsPhysicalSpace2D::Load
	Memory::WriteInt(0x005F6627 + 1, floor(-m_nGameHeight / 2));	//push -300 ;
	Memory::WriteInt(0x0066BACE + 2, floor(-m_nGameWidth / 2));	//and ecx,-400
	Memory::WriteInt(0x009B76BD + 3, floor(-m_nGameHeight / 2));	//push -300
	Memory::WriteInt(0x009B76CB + 3, floor(m_nGameHeight / 2));	//push 300

	// ui status bar approximately 80px in height, add extra spacing for padding
	// exp/meso feed, bottom right
	Memory::WriteInt(0x0089B639 + 1, m_nGameHeight - 100);	//Origin Y
	Memory::WriteInt(0x0089B6F7 + 1, m_nGameWidth - 300);	//Origin X
	Memory::WriteInt(0x0089B796 + 1, m_nGameHeight - 100);	//Origin Y (fixes reset)
	Memory::WriteInt(0x0089BA03 + 1, m_nGameWidth - 300);	//Origin X (fixes reset)

	// 710 (width to menu button) - (82 (width of context menu) / 2) 
	Memory::WriteInt(0x00849E3F + 1, 710 - 87 / 2);	// Menu 
	// 140 (height of context menu) + 73 (height of status bar)
	Memory::WriteInt(0x00849E39 + 1, m_nGameHeight - (140 + 73));	// Menu Y

	// 766 (width to menu button) - (87 (width of context menu) / 2)
	Memory::WriteInt(0x0084A5BD + 1, 766 - 87 / 2);	// ShortCut Menu X
	// 247 (height of context menu) + 73 (height of status bar)
	Memory::WriteInt(0x0084A5B7 + 1, m_nGameHeight - (247 + 73));	// ShortCut Y

	// CFadeWnd__SetOption
	const int yOffset[] = { // original y = 508
		0x00523BB1,// Buddy CH
		0x00523359,// Party Add
		0x00522E65,// Buddy Add
		0x0052378B,// Guild Inv
		0x0052397D,// Alliance
		0x0052307E,// Miniroom Trade Req
		0x005243DB,// Family
		0x00523595,// Quest
		0x00522C73,// Messenger
		0x00523154,// Memo
		0x00523DA5,// Delivery
		0x00523FA3,// New Year Card
		0x0052418C,// Stat Change?
	};
	const int xOffset[] = { // original x = 464
		0x00523BC5,// Buddy CH
		0x0052336D,// Party Add
		0x00522E79,// Buddy Add ; move left ~43px
		0x0052379F,// Guild Inv
		0x00523991,// Alliance
		0x00523092,// Miniroom Trade Req
		0x005243EF,// Family
		0x005235A9,// Quest
		0x00522C87,// Messenger
		0x0052315C,// Memo
		0x00523DC5,// Delivery
		0x00523FB7,// New Year Card
		0x005241A0,// Stat Change?
	};

	//get array length of yOffset
	const int yOffsetLength = std::size(yOffset);
	for (int i = 0; i < yOffsetLength; i++) {
		Memory::WriteInt(yOffset[i] + 1, 610);
		Memory::WriteInt(xOffset[i] + 1, 463);
	}

	Memory::WriteInt(0x0055BB2F + 1, floor(-m_nGameHeight / 2));	// LimitedView::Init Y
	Memory::WriteInt(0x0055BB35 + 1, floor(-m_nGameWidth / 2));	// LimitedView::Init X

	Memory::WriteInt(0x0055B808 + 1, m_nGameHeight);	// LimitedView::Init H
	Memory::WriteInt(0x0055B80D + 1, m_nGameWidth);	// LimitedView::Init W

	Memory::WriteByte(0x0055BEEE, 127); // LimitedView::DrawViewRange Clear Y
	Memory::WriteInt(0x0055BEE8, floor(m_nGameWidth / 2 - 316 / 2)); // LimitedView::DrawViewRange X

	Memory::WriteByte(0x0055C081, 127); // // LimitedView::DrawViewRange Y
	Memory::WriteInt(0x0055C087, floor(m_nGameWidth / 2 - 316 / 2)); // LimitedView::DrawViewRange Clear X

	// megaphone x position adjustment
	Memory::WriteInt(0x0045B417 + 1, m_nGameWidth - 220);
	Memory::WriteInt(0x0045B97E + 1, m_nGameWidth + 100); //push 800 ; CAvatarMegaphone::ByeAvatarMegaphone
	Memory::WriteInt(0x0045A5CB + 1, m_nGameWidth); //push 800 ; CAvatarMegaphone ; CreateWnd


	if (m_nGameHeight != 600 || m_nGameWidth != 800) {
		Memory::WriteInt(0x005F481E + 1, m_nGameHeight);//push -300
		Memory::WriteInt(0x005F4824 + 1, m_nGameWidth); //push -400
		Logger::Info("[Client] Custom resolution found, hiding login screen book frame");
	}
}

void Client::ApplyMods() {
	Memory::CodeCave(ApplyCursorVectorPosScrollFix, 0x009E808D, 5);
	Logger::Info("[Client] Applying scroll wheel fix");

	Memory::CodeCave(ApplyHairRangeFix, 0x005C94FC, 8);
	Logger::Info("[Client] Applying hair range fix");

	// force window to be created in windowed mode
	// Memory::WriteInt(0x009F7A9B + 1, 0);
	BYTE patch[4] = { 0xB8, 0x00, 0x00, 0x00 };
	Memory::WriteMemory(0x009F7A9B, patch, sizeof(patch));	// mov eax, 0

	// CLogo start-up animation
	Memory::FillBytes(0x0062EE54, 0x90, 21);
	// Typable PIN
	//Memory::FillBytes(0x004CA8BA, 0x90, 2);

	// how fast the character takes to rest (lower is faster); default -30
	//Memory::WriteByte(0x0045230D, -127)

	// Genderless equips
	//Memory::FillBytes(0x00460AED, (BYTE)Memory::ASM::nop, 2);

	// Player emotion delay (milliseconds)
	//Memory::WriteInt(0x00A244AF, 100);

	// disable SP_5394_UI_UIWINDOWIMG_SKILLUP_BACKGRD popup
	//Memory::FillBytes(0x00A20006, (BYTE)Memory::ASM::nop, 2);

	// CUIStatusBar::ChatLogAdd simple max line count
	Memory::WriteByte(0x008DB387 + 3, 0x7F);

	// CActionMan::SweepCache m_tLastSweepCache delay (milliseconds, default 60000)
	Memory::WriteInt(0x00411BE2, 10000);
	// CActionMan:SweepCache tCacheExpire (milliseconds, default 300000)
	Memory::WriteInt(0x00411CBD + 1, 30000);
	Memory::WriteInt(0x0041201A + 2, 30000);
	Memory::WriteInt(0x00412388 + 2, 30000);
	Memory::WriteInt(0x00411D70 + 2, 30000);
	Memory::WriteInt(0x00411E13 + 2, 30000);
	Memory::WriteInt(0x00411EC5 + 2, 30000);
	Memory::WriteInt(0x00411F68 + 2, 30000);
	Memory::WriteInt(0x004120BD + 2, 30000);
	Memory::WriteInt(0x00412125 + 1, 30000);
	Memory::WriteInt(0x00412303 + 2, 30000);
}

void Client::PatchIP(const std::string& ip) {
	if (ip.length() > 15) {
		Logger::Warn("[Client] IP Address is too long (%d > 15). Skipping IP patch.", ip.length());
		return;
	}

	if (ip.empty()) {
		Logger::Warn("[Client] No IP Address provided. Skipping IP patch.");
		return;
	}

	Memory::WriteByte(0x006FE084, static_cast<unsigned char>(ip.length()));
	Memory::WriteString(0x006FE085, ip.c_str(), ip.length() + 1); // +1 to include null terminator

	Memory::WriteByte(0x006FE094, static_cast<unsigned char>(ip.length()));
	Memory::WriteString(0x006FE095, ip.c_str(), ip.length() + 1);

	Memory::WriteByte(0x006FE0A4, static_cast<unsigned char>(ip.length()));
	Memory::WriteString(0x006FE0A5, ip.c_str(), ip.length() + 1);
	Logger::Info("[Client] Patched IP Address to %s", ip.c_str());
}

DWORD skillup_btn_Array[48] = { 0 };

void Client::ExpandedUI() {
	////Stat window x button delete
	Memory::WriteByte(0x008C485F + 1, 0x00);

	////Detail Button Stat window move
	Memory::WriteByte(0x008C4E20 + 1, 0x5F);

	////Stat Detail Back Button move
	Memory::WriteByte(0x008C2754 + 1, 0xE9);

	////Ap Up Button Stat window move
	Memory::WriteInt(0x008C7AD9 + 1, 188);

	// Other Stat UI alignment
	//Stat Window Details Render size increase
	Memory::WriteByte(0x008C510A, 0x68);
	Memory::WriteValue(0x008C510A + 1, 0x1F4);

	////Increase Stat UI render
	Memory::WriteValue(0x008C6C72 + 1, 0x000000E0);
	Memory::WriteValue(0x008C5760 + 1, 0x000000E0);
	Memory::WriteValue(0x008C4AB3 + 1, 0x00000105);

	Memory::WriteInt(0x008C4EA2 + 1, 208);   //Window Pos, first open X
	Memory::WriteInt(0x008C5760 + 1, 208);   //Window Pos, open/close X
	Memory::WriteInt(0x008C6C72 + 1, 208);   //Window Pos, after move X

	// Expanded Skills - Goose
	Memory::WriteByte(0x008AA86F + 1, 0x73); // Extend rendering area to fit modified wz
	Memory::WriteByte(0x008AACD5 + 1, 0xF0); // Extends scrollbar
	Memory::WriteByte(0x008AAE23 + 1, 0x59); // Moves Macro button down

	Memory::WriteByte(0x008AD9F2 + 2, 0x4F); // Draw extra tooltips
	Memory::WriteByte(0x008ACE76 + 3, 0x66); // Draw Extra icons
	Memory::WriteByte(0x008AD7B4 + 2, 0xFB); // Scrollbar Fix
	Memory::WriteByte(0x008AC4DF + 1, 0x5B); // Skillpoints Y offset
	Memory::WriteByte(0x008AADAC + 3, 0x67); // Level-up buttons expanded
	Memory::WriteByte(0x008AB929 + 2, 0xE0); // Makes new buttons clickable

	Memory::WriteByte(0x008AD903 + 2, 0x06); // Increases buttons to be read in SetButton
	Memory::WriteByte(0x008AD7F8 + 2, 0x06); // Increases buttons to be read in SetButton

	//CUISkill::OnCreate - Goose
	Memory::WriteByte(0x008AAD3C + 1, 5); //lea eax
	Memory::WriteInt(0x008AAD3C + 2, (DWORD)&skillup_btn_Array + 12);

	//CUISKill::SetButton - Goose
	Memory::WriteByte(0x008AD920 + 1, 0x34); // lea ecx, [eax*8..
	Memory::WriteByte(0x008AD920 + 2, 0xC5); // lea ecx, [eax*8..
	Memory::WriteInt(0x008AD920 + 3, (DWORD)&skillup_btn_Array + 12);
}

// Custom Skill work - ported from Merogie
#pragma region Custom Skill Work

int doActiveJmpBack = 0x0096793B; // Jump Location
int aBuff = 0x00969284;
int aMelee = 0x009690AE;
int aMagic = 0x0096928B;
int aShoot = 0x009690E9;
int aPrepare = 0x00969229;
int aTeleport = 0x00969146;
int aFlying = 0x009683ED;
int aRecovery = 0x00969217;
int aBoundJump = 0x0096897A;
int aSummon = 0x009689DF;
int aCombatStep = 0x00969026;

void _declspec(naked) doActiveSkills()
{
	_asm
	{
		mov eax, 2101006
		cmp esi, eax
		je [magic]
		mov eax, 5111007
		cmp esi, eax
		je [melee]
		mov eax, 1211018
		cmp esi, eax
		je [melee]
		mov eax, 1211017
		cmp esi, eax
		je [melee]
		mov eax, 1211016
		cmp esi, eax
		je [melee]
		mov eax, 1211015
		cmp esi, eax
		je [melee]
		mov eax, 1211014
		cmp esi, eax
		je [melee]
		mov eax, 1211013
		cmp esi, eax
		je [melee]
		mov eax, 3111007
		cmp esi, eax
		je [shoot]
		mov eax, 3211007
		cmp esi, eax
		je [shoot]
		mov eax, 4121010
		cmp esi, eax
		je [melee]
		mov eax, 4221052
		cmp esi, eax
		je [melee]
		mov eax, 4211011
		cmp esi, eax
		je [melee]
		mov eax, 1201013
		cmp esi, eax
		je [melee]

		mov eax, 2301005
		jmp [doActiveJmpBack]

		buff : jmp [aBuff]
		melee : jmp [aMelee]
		magic : jmp [aMagic]
		shoot : jmp [aShoot]
		prep : jmp [aPrepare]
		tele : jmp [aTeleport]
		fly : jmp [aFlying]
		recover : jmp [aRecovery]
		jump : jmp [aBoundJump]
		summon : jmp [aSummon]
		combat : jmp [aCombatStep]
	}
}

bool isSkillIDMatched(int nSkillID)
{
	const int skillIDs[] =
	{
		2101006, 1121012, 2321010, 5111007,
		1211018, 1211017, 1211016, 1211015, 1211014, 1211013,
		1201013,
		3111007, 3211007,
		4121010,
		4211011, 4221052
	};
	return std::find(std::begin(skillIDs), std::end(skillIDs), nSkillID) != std::end(skillIDs);
}

auto pDoActiveSkill = (int(__thiscall*)(int, int, int, int))0x00966F7A;
int(__fastcall CUserLocal__DoActiveSkill_t)(int _This, void* edx, int nSkillID, unsigned int nScanCode, int pnConsumeCheck)
{
	if (isSkillIDMatched(nSkillID))
	{
		Memory::CodeCave((void*)doActiveSkills, 0x0096792A, 0);
	}
	else
	{
		Memory::WriteByte(0x0096792A, 0x0F);
		Memory::WriteByte(0x0096792A + 1, 0x8F);
		Memory::WriteByte(0x0096792A + 2, 0x71);
		Memory::WriteByte(0x0096792A + 3, 0x09);
		Memory::WriteByte(0x0096792A + 4, 0x00);
	}
	return pDoActiveSkill(_This, nSkillID, nScanCode, pnConsumeCheck);
}

typedef int(__cdecl* is_attack_area_set_by_data_t)(int nSkillID);
is_attack_area_set_by_data_t _is_attack_area_set_by_data;
int __cdecl is_attack_area_set_by_data(int nSkillID)
{
	if (nSkillID == 2101006 || nSkillID == 2321010 ||
		nSkillID == 1001005 || nSkillID == 1001004 ||
		nSkillID == 5111007 ||
		nSkillID == 1211018 || nSkillID == 1211017 || nSkillID == 1211016 || nSkillID == 1211015 || nSkillID == 1211014 || nSkillID == 1211013 ||
		nSkillID == 1201013 ||
		nSkillID == 4121010 ||
		nSkillID == 4211011 || nSkillID == 4221052
		)
	{
		return 1;
	}
	return _is_attack_area_set_by_data(nSkillID);
}

typedef int(__cdecl* is_attack_area_set_by_data_crit_t)(int nSkillID);
is_attack_area_set_by_data_crit_t _is_attack_area_set_by_data_crit;
int __cdecl is_attack_area_set_by_data_crit(int nSkillID)
{
	if (nSkillID == 3211007 || nSkillID == 3111007)
	{
		return 1;
	}
	return _is_attack_area_set_by_data_crit(nSkillID);
}

typedef int(__cdecl* is_rect_attack_shoot_skill_t)(int nSkillID);
is_rect_attack_shoot_skill_t _is_rect_attack_shoot_skill;
int __cdecl is_rect_attack_shoot_skill(int nSkillID)
{
	if (nSkillID == 3001004 ||
		nSkillID == 4101005 ||
		nSkillID == 2101005 || nSkillID == 2101006
		)
	{
		return 1;
	}
	return _is_rect_attack_shoot_skill(nSkillID);
}

const void* return_Address_LtRb = reinterpret_cast<void*>(0x00953E5C);
__declspec(naked) void LtRb_Eval() {
	__asm {
		cmp dword ptr[ebp - 16], 4101005
		je Label_return_LtRb
		cmp dword ptr[ebp - 16], 3001004
		je Label_return_LtRb
		mov ecx, [ebp - 180]
		jmp [Label_return_LtRb]

		Label_return_LtRb:
		jmp [return_Address_LtRb]
	}
}

void Client::CustomSkills() {
	Memory::SetHook(true, reinterpret_cast<void**>(&pDoActiveSkill), CUserLocal__DoActiveSkill_t);

	_is_attack_area_set_by_data = reinterpret_cast<is_attack_area_set_by_data_t>(0x007666CB);
	Memory::SetHook(true, reinterpret_cast<void**>(&_is_attack_area_set_by_data), is_attack_area_set_by_data);

	_is_attack_area_set_by_data_crit = reinterpret_cast<is_attack_area_set_by_data_crit_t>(0x00766867);
	Memory::SetHook(true, reinterpret_cast<void**>(&_is_attack_area_set_by_data_crit), is_attack_area_set_by_data_crit);

	_is_rect_attack_shoot_skill = reinterpret_cast<is_rect_attack_shoot_skill_t>(0x00766722);
	Memory::SetHook(true, reinterpret_cast<void**>(&_is_rect_attack_shoot_skill), is_rect_attack_shoot_skill);

	Memory::CodeCave(LtRb_Eval, 0x00953E2C, 6);
}

#pragma endregion

#pragma region Existing Skill Modifications

DWORD dwFireArrow = 0x00955DA8;
DWORD dwFireArrowRet = 0x00955DAD;
DWORD dwFireSucc = 0x00956372;
__declspec(naked) void FireArrow() {
	__asm {
		cmp eax, 2101004
		je success
		cmp eax, 2101005
		je success
		cmp eax, 12001003
		je success
		cmp eax, 2001005
		je success
		cmp eax, 2301005
		je success
		cmp eax, 2121006
		je success
		cmp eax, 2321007
		je success
		cmp eax, 2201004
		je success
		cmp eax, 0x0021E3CB
		jmp dwFireArrowRet
		success :
		jmp dwFireSucc
	}
}

DWORD dwFireBulletAdd = 0x00956445;
DWORD dwFireBulletSucc = 0x0095645B;
DWORD dwFireBulletRet = 0x0095644E;
__declspec(naked) void FireArrowBullet() {
	__asm {
		cmp dword ptr[ebp - 0x14], 2101005
		je success
		cmp dword ptr[ebp - 0x14], 2101004
		je success
		cmp dword ptr[ebp - 0x14], 2101006
		je success
		cmp dword ptr[ebp - 0x14], 2301006
		je success
		cmp dword ptr[ebp - 0x14], 2321007
		je success
		jmp dwFireBulletRet
		success :
		jmp dwFireBulletSucc
	}
}

void Client::ExistingSkills() {
	Memory::CodeCave(FireArrow, dwFireArrow, 5);
	Memory::CodeCave(FireArrowBullet, dwFireBulletAdd, 5);
	Memory::FillBytes(0x0095644A, 0x90, 2);
}

#pragma endregion

// ============================= QuickSlot Expansion =============================
// Ported from Merogie DLL - Expands quickslot bar from 8 to 26 slots
#pragma region QuickSlot Expansion

// s_aDefaultQKM (unused reference copy, kept for parity)
unsigned char Array_aDefaultQKM[27 * 4] = {
	42, 0, 0, 0,
	82, 0, 0, 0,
	71, 0, 0, 0,
	73, 0, 0, 0,
	2, 0, 0, 0,
	3, 0, 0, 0,
	4, 0, 0, 0,
	5, 0, 0, 0,
	6, 0, 0, 0,
	30, 0, 0, 0,
	31, 0, 0, 0,
	32, 0, 0, 0,
	33, 0, 0, 0,
	29, 0, 0, 0,
	83, 0, 0, 0,
	79, 0, 0, 0,
	81, 0, 0, 0,
	16, 0, 0, 0,
	17, 0, 0, 0,
	18, 0, 0, 0,
	19, 0, 0, 0,
	20, 0, 0, 0,
	44, 0, 0, 0,
	45, 0, 0, 0,
	46, 0, 0, 0,
	47, 0, 0, 0,
	52, 0, 0, 0
};

// s_ptShortKeyPos - 26 slot position pairs (x, y)
unsigned char Array_ptShortKeyPos[] = {
	7, 0, 0, 0,
	8, 0, 0, 0,
	42, 0, 0, 0,
	8, 0, 0, 0,
	77, 0, 0, 0,
	8, 0, 0, 0,
	112, 0, 0, 0,
	8, 0, 0, 0,
	147, 0, 0, 0,
	8, 0, 0, 0,
	182, 0, 0, 0,
	8, 0, 0, 0,
	217, 0, 0, 0,
	8, 0, 0, 0,
	252, 0, 0, 0,
	8, 0, 0, 0,
	287, 1, 0, 0,
	8, 0, 0, 0,
	322, 1, 0, 0,
	8, 0, 0, 0,
	357, 1, 0, 0,
	8, 0, 0, 0,
	392, 1, 0, 0,
	8, 0, 0, 0,
	427, 1, 0, 0,
	8, 0, 0, 0,
	7, 0, 0, 0,
	41, 0, 0, 0,
	42, 0, 0, 0,
	41, 0, 0, 0,
	77, 0, 0, 0,
	41, 0, 0, 0,
	112, 0, 0, 0,
	41, 0, 0, 0,
	147, 0, 0, 0,
	41, 0, 0, 0,
	182, 0, 0, 0,
	41, 0, 0, 0,
	217, 0, 0, 0,
	41, 0, 0, 0,
	252, 0, 0, 0,
	41, 0, 0, 0,
	287, 1, 0, 0,
	41, 0, 0, 0,
	322, 1, 0, 0,
	41, 0, 0, 0,
	357, 1, 0, 0,
	41, 0, 0, 0,
	392, 1, 0, 0,
	41, 0, 0, 0,
	427, 1, 0, 0,
	41, 0, 0, 0
};

// s_aDefaultQKM_0 - default key-to-slot mapping for expanded bar
unsigned char Array_aDefaultQKM_0[28 * 4] = {
	42, 0, 0, 0,
	82, 0, 0, 0,
	71, 0, 0, 0,
	73, 0, 0, 0, //4
	29, 0, 0, 0,
	83, 0, 0, 0,
	79, 0, 0, 0,
	81, 0, 0, 0, //8
	42, 0, 0, 0,
	82, 0, 0, 0,
	71, 0, 0, 0,
	73, 0, 0, 0, //12
	29, 0, 0, 0,
	83, 0, 0, 0,
	79, 0, 0, 0,
	81, 0, 0, 0, //16
	84, 0, 0, 0,
	85, 0, 0, 0,
	86, 0, 0, 0,
	87, 0, 0, 0, //20
	88, 0, 0, 0,
	89, 0, 0, 0,
	29, 0, 0, 0,
	29, 0, 0, 0, //24
	29, 0, 0, 0,
	29, 0, 0, 0,
	29, 0, 0, 0,
};

// Expanded slot info array
unsigned char Array_Expanded[312] = {
	4, 4, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 1, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 2, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 3, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 5, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 6, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 7, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 8, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
	4, 10, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 11, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 12, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 13, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 14, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 15, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 16, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 17, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 23, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 24, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 25, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 26, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	4, 27, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	5, 50, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	5, 51, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	5, 52, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
	5, 53, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0
};

// Cooldown tracking array (all 0xFF)
unsigned char cooldown_Array[128] = {
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255
};

// Helper address pointers for code caves
DWORD Array_aDefaultQKM_Address = (DWORD)&Array_aDefaultQKM;
DWORD Array_mystery_Address = (DWORD)&Array_Expanded;
DWORD Array_mystery_Address_plus = (DWORD)&Array_Expanded + 1;
DWORD cooldown_Array_Address = (DWORD)&cooldown_Array;
DWORD Array_Expanded_Testing_Cooldown_fix_Address = (DWORD)&cooldown_Array;

// Code cave: restores the skill array to 0s on field change - Thank you Max
_declspec(naked) void Restore_Array_Expanded()
{
	_asm {
		lea eax, [esi + 0D7Ch]
		push esi
		push edi
		push ecx
		mov esi, [Array_Expanded_Testing_Cooldown_fix_Address]
		mov edi, Array_mystery_Address
		mov ecx, 78
		rep movsd
		pop ecx
		pop edi
		pop esi
		push 0x008CFE03;
		ret;
	}
}

// Code cave: CompareValidateFuncKeyMappedInfo expansion
DWORD CompareValidate_Retn = 0x8DD8BD;
_declspec(naked) void CompareValidateFuncKeyMappedInfo_cave()
{
	_asm
	{
		push 0x138;
		push 0x0;
		push eax;
		pushad;
		popad;
		jmp CompareValidate_Retn
	}
}

// Code cave: sub_9FA0CB expansion (ZAllocEx alloc size)
DWORD sub_9FA0CB_cave_retn_1 = 0x9FA0E1;
_declspec(naked) void sub_9FA0CB_cave()
{
	_asm {
		test eax, eax;
		jne label;
		push 0xD4;
		pushad;
		popad;
		jmp sub_9FA0CB_cave_retn_1
			label :
		push 0x138;
		push 0x0;
		push eax;
		pushad;
		popad;
		jmp CompareValidate_Retn
	}
}

// Code cave: sDefaultQuickslotKeyMap initialization
_declspec(naked) void sDefaultQuickslotKeyMap_cave()
{
	_asm {
		push ebx;
		push esi;
		push edi;
		xor edx, edx;
		mov ebx, ecx;
		call label;
		nop;
		lea edi, dword ptr ds : [ebx + 0x4] ;
		mov ecx, 0x1A;
		mov esi, Array_aDefaultQKM_Address;
		rep movsd;
		lea edi, dword ptr ds : [ebx + 0x6C] ;
		mov ecx, 0x1A;
		mov esi, Array_aDefaultQKM_Address;
		rep movsd;
		pop edi;
		pop esi;
		pop ebx;
		ret;
	label:
		push esi;
		mov esi, ecx;
		lea eax, dword ptr ds : [esi + 0x4] ;
		push 0x72B7C2;
		ret;
	}
}

// Code cave: DefaultQuickslotKeyMap restore
_declspec(naked) void DefaultQuickslotKeyMap_cave()
{
	_asm {
		push esi;
		push edi;
		lea eax, dword ptr ds : [ecx + 0x4] ;
		mov esi, Array_aDefaultQKM_Address;
		mov ecx, 0x1A;
		mov edi, eax;
		rep movsd;
		pop edi;
		pop esi;
		ret;
	}
}

void Client::QuickSlot() {
	// Draw rest of quickslot bar
	Memory::WriteByte(0x008D155C + 1, 0xF0);
	Memory::WriteByte(0x008D155C + 2, 0x03);
	Memory::WriteByte(0x008D182E + 1, 0xF0); // Draw rest of hotkeys
	Memory::WriteByte(0x008D182E + 2, 0x03);
	Memory::WriteByte(0x008D1AC0 + 1, 0xF0); // Draw rest of cooldowns - TY Rulax
	Memory::WriteByte(0x008D1AC0 + 2, 0x03);

	//----CQuickslotKeyMappedMan::CQuickslotKeyMappedMan
	Memory::WriteInt(0x0072B7CE + 1, (DWORD)&Array_aDefaultQKM_0);
	Memory::WriteInt(0x0072B8EB + 1, (DWORD)&Array_aDefaultQKM_0);

	//----CUIStatusBar::CQuickSlot::CompareValidateFuncKeyMappedInfo
	Memory::WriteByte(0x008DD916, 0x1A); // increase 8 --> 26
	Memory::WriteByte(0x008DD8AD, 0x1A); // increase 8 --> 26
	Memory::WriteByte(0x008DD8FD, 0xBB);
	Memory::WriteInt(0x008DD8FD + 1, (DWORD)&Array_Expanded);
	Memory::WriteByte(0x008DD8FD + 5, 0x90); //Errant byte
	Memory::WriteByte(0x008DD898, 0xB8);
	Memory::WriteInt(0x008DD898 + 1, (DWORD)&Array_Expanded);
	Memory::WriteByte(0x008DD898 + 5, 0x90); //Errant Byte

	//----CUIStatusBar::CQuickSlot::Draw
	Memory::WriteByte(0x008DE75E + 3, 0x6C);
	Memory::WriteByte(0x008DDF99, 0xB8);
	Memory::WriteInt(0x008DDF99 + 1, (DWORD)&Array_Expanded);
	Memory::FillBytes(0x008DDF99 + 5, 0x90, 3); // Nopping errant operations

	//----CUIStatusBar::OnMouseMove
	Memory::WriteByte(0x008D7F1E + 1, 0x34);
	Memory::WriteByte(0x008D7F1E + 2, 0x85);
	Memory::WriteInt(0x008D7F1E + 3, (DWORD)&Array_Expanded);

	//----CUIStatusBar::CQuickSlot::GetPosByIndex
	Memory::WriteInt(0x008DE94D + 2, (DWORD)&Array_ptShortKeyPos);
	Memory::WriteInt(0x008DE955 + 2, (DWORD)&Array_ptShortKeyPos + 4);
	Memory::WriteByte(0x008DE941 + 2, 0x1A); //change cmp 8 --> cmp 26

	//CUIStatusBar::GetShortCutIndexByPos
	Memory::WriteInt(0x008DE8F4 + 1, (DWORD)&Array_ptShortKeyPos + 4);
	Memory::WriteByte(0x008DE926 + 1, 0x3E);

	//CUIStatusBar::CQuickSlot::DrawSkillCooltime
	Memory::WriteByte(0x008E099F + 3, 0x1A);
	Memory::WriteByte(0x008E069D, 0xBE);
	Memory::WriteInt(0x008E069D + 1, (DWORD)&cooldown_Array); //Pass enlarged FFFFF array
	Memory::WriteByte(0x008E069D + 5, 0x90); //Errant byte
	Memory::WriteByte(0x008E06A3, 0xBF);
	Memory::WriteInt(0x008E06A3 + 1, (DWORD)&Array_Expanded + 1);
	Memory::WriteByte(0x008E06A3 + 5, 0x90);

	//----CDraggableMenu::OnDropped
	Memory::WriteByte(0x004F928A + 2, 0x1A); //change cmp 8 --> cmp 26
	//----CDraggableMenu::MapFuncKey
	Memory::WriteByte(0x004F93F9 + 2, 0x1A); //change cmp 8 --> cmp 26
	//----CUIKeyConfig::OnDestroy
	Memory::WriteByte(0x00833797 + 2, 0x6C); // Updates the offset to 108 (triple)
	Memory::WriteByte(0x00833841 + 2, 0x6C);
	Memory::WriteByte(0x00833791 + 1, 0x68); // push 68h (triple)
	Memory::WriteByte(0x0083383B + 1, 0x68);
	//----CUIKeyConfig::~CUIKeyConfig
	Memory::WriteByte(0x0083287F + 2, 0x6C); // triple the base value
	Memory::WriteByte(0x00832882 + 1, 0x68); // push 68h (triple)
	//----CQuickslotKeyMappedMan::SaveQuickslotKeyMap
	Memory::WriteByte(0x0072B8C0 + 2, 0x6C);
	Memory::WriteByte(0x0072B8A0 + 1, 0x68);
	Memory::WriteByte(0x0072B8BD + 1, 0x68);
	//----CQuickslotKeyMappedMan::OnInit
	Memory::WriteByte(0x0072B861 + 1, 0x68); // push 68h (triple)
	Memory::WriteByte(0x0072B867 + 2, 0x6C);
	//----CUIKeyConfig::CNoticeDlg::OnChildNotify
	Memory::WriteByte(0x00836A1E + 1, 0x68); // push 68h (triple)
	Memory::WriteByte(0x00836A21 + 2, 0x6C);

	// CODECAVES CLIENT EDITS
	Memory::CodeCave(CompareValidateFuncKeyMappedInfo_cave, 0x8DD8B8, 5);
	Memory::CodeCave(sub_9FA0CB_cave, 0x9FA0DB, 5);
	Memory::CodeCave(sDefaultQuickslotKeyMap_cave, 0x72B7BC, 5);
	Memory::CodeCave(DefaultQuickslotKeyMap_cave, 0x72B8E6, 5);
	Memory::CodeCave(Restore_Array_Expanded, 0x008CFDFD, 6); //restores the skill array to 0s
}

#pragma endregion
// ============================= QuickSlot Expansion End =============================

void Client::ApplyDamageCap() {
	Memory::WriteDouble(0x00AFE8A0, setDamageCap);
	int setDamageCapInt = static_cast<int>(setDamageCap < 0 ? setDamageCap - 0.5 : setDamageCap + 0.5);
	Memory::WriteInt(0x008C3304 + 1, setDamageCapInt);
}

// Quality of Life Improvements - Ported from Merogie
#pragma region Quality of Life Work

int wordMapX = 0, wordMapY = 0;
DWORD wordMapUIccRtn = 0x009EB5A1;
void __declspec(naked) wordMapUIcc()
{
	__asm {
		push 20Ch
		push 29Ah
		push wordMapY
		push wordMapX
		}
}

// Class-specific QoL Caves
DWORD dwSP = 0x0079023C;
DWORD dwShadowPartnerDamagrResult = 0x0079024B;
void __declspec(naked) PositionShadowPartnerDamageSkill() {
	__asm {
		push edx
		push ebp
		mov ebp, edx
		cdq
		imul ebp
		pop ebp
		push 100
		pop edi
		idiv edi
		mov dword ptr ss : [ebp - 8] , eax
		fild dword ptr ss : [ebp - 8]
		pop edx
		jmp dwShadowPartnerDamagrResult
	}
}

DWORD dwBB = 0x00967ECC;
DWORD dwBBReturn = 0x00967ED2;
DWORD dwBBS = 0x0096928B;
void __declspec(naked) BigBang() {
	__asm {
		je BBS
		jmp dword ptr[dwBBReturn]
		BBS:
		jmp dword ptr[dwBBS]
	}
}

DWORD dwBB2 = 0x00967DEE;
DWORD dwBB2Return = 0x00967DF4;
DWORD dwBBS2 = 0x0096928B;
void __declspec(naked) BigBang2() {
	__asm {
		je BBS2
		jmp dword ptr[dwBB2Return]
		BBS2:
		jmp dword ptr[dwBBS2]
	}
}

DWORD dwBB3 = 0x00967D10;
DWORD dwBB3Return = 0x00967D16;
DWORD dwBBS3 = 0x0096928B;
void __declspec(naked) BigBang3() {
	__asm {
		je BBS3
		jmp dword ptr[dwBB3Return]
		BBS3 :
		jmp dword ptr[dwBBS3]
	}
}

DWORD dwPA = 0x00968048;
DWORD dwPAReturn = 0x00967B8B;
DWORD dwPAS = 0x009690E9;
void __declspec(naked) PA() {
	__asm {
		je PAS
		jmp dword ptr[dwPAReturn]
		PAS:
		jmp dword ptr[dwPAS]
	}
}

DWORD dwCB = 0x00968278;
DWORD dwCBReturn = 0x00967B8B;
DWORD dwCBS = 0x009690AE;
void __declspec(naked) CorkscrewBlow() {
	__asm {
		je CBS
		jmp dword ptr[dwCBReturn]
		CBS:
		jmp dword ptr[dwCBS]
	}
}

DWORD dwRecoilShot = 0x00953646;
DWORD dwRecoilShotRet = 0x0095364D;
DWORD dwRecoilShotSucc = 0x00953669;
void __declspec(naked) RecoilShotLowerCD() {
	__asm {
		cmp eax, 5201006
		je success
		jmp dwRecoilShotRet
		success :
		mov eax, 100
		jmp dwRecoilShotSucc
	}
}

int rangeCL = 225;
DWORD dwCL = 0x006788C3;
DWORD dwChainLightningResult = 0x006788CA;
void __declspec(naked) CLBounceBack() {
	__asm {
		mov[ebp - 4], eax
		mov eax, esi
		add eax, rangeCL
		jmp dwChainLightningResult
	}
}

DWORD dwCL2 = 0x006788D4;
DWORD dwChainLightning2Result = 0x006788D9;
void __declspec(naked) CLBounceBack2() {
	__asm {
		mov eax, [ecx]
		push esi
		sub esi, rangeCL
		mov[ebp - 4], esi
		pop esi
		jmp dwChainLightning2Result
	}
}

DWORD dwCItemInfoEQUIPITEMIsAbleToStickWithWeapon = 0x0046D39C;
typedef int(__fastcall* CItemInfoEQUIPITEMIsAbleToStickWithWeapon_t)(void* pThis, void* edx, int nItemID);
CItemInfoEQUIPITEMIsAbleToStickWithWeapon_t _CItemInfoEQUIPITEMIsAbleToStickWithWeapon = (CItemInfoEQUIPITEMIsAbleToStickWithWeapon_t)dwCItemInfoEQUIPITEMIsAbleToStickWithWeapon;
int __fastcall CItemInfoEQUIPITEMIsAbleToStickWithWeapon_Hook(void* pThis, void* edx, int nItemID) {
	return 1;
}

const DWORD dwHairFaceUncap1 = 0x005C94F3;
const DWORD dwHairFaceUncap2 = 0x009ACA9B;
const int dwHairFaceUncapNOPs = 18;
const DWORD dwHairFaceUncapCapRetn = 0x005C9505;
const DWORD dwHairFaceUncapFaceRetn = 0x005C95BF;
const DWORD dwHairFaceUncapHairRetn = 0x005C958D;
const DWORD dwHairFaceUncapRetn = 0x009ACAAD;
void __declspec(naked) HairFaceIdUncap1() {
	__asm {
		cmp eax, 0x2
		je FACE_RET
		cmp eax, 0x5
		je FACE_RET
		cmp eax, 0x3
		je HAIR_RET
		cmp eax, 0x4
		je HAIR_RET
		cmp eax, 0x6
		je HAIR_RET
		jmp CAP_RET
		FACE_RET:
		jmp dword ptr[dwHairFaceUncapFaceRetn]
		HAIR_RET:
		jmp dword ptr[dwHairFaceUncapHairRetn]
		CAP_RET:
		jmp dword ptr[dwHairFaceUncapCapRetn]
	}
}

void __declspec(naked) HairFaceIdUncap2() {
	__asm {
		cmp eax, 0x2
		je FACE_RET
		cmp eax, 0x5
		je FACE_RET
		cmp eax, 0x3
		je HAIR_RET
		cmp eax, 0x4
		je HAIR_RET
		cmp eax, 0x6
		je HAIR_RET
		jmp SKIN_RET
		FACE_RET:
		mov eax, 0x0
		mov ecx, 0x0
		jmp JMP_RET
		HAIR_RET:
		mov eax, 0x1
		mov ecx, 0x1
		jmp JMP_RET
		SKIN_RET:
		mov eax, 0x2
		mov ecx, 0x2
		jmp JMP_RET
		JMP_RET:
		jmp dword ptr[dwHairFaceUncapRetn]
	}
}

// UI and Misc QoL Caves
int MoreGainMsgsOffset = 6;
DWORD dwMoreGainMsgsRetn = 0x008DB4C4;
void __declspec(naked) ccMoreGainMsgs() {
	__asm {
		mov eax, DWORD PTR[edi + 0x10]
		cmp eax, MoreGainMsgsOffset
		jmp dword ptr[dwMoreGainMsgsRetn]
	}
}

int yOffsetOfMuruengraidPlayer = 50; int xOffsetOfMuruengraidPlayer = 169;
DWORD dwMuruengraidPlayerRetn = 0x00554A18;
void __declspec(naked) ccMuruengraidPlayer() {
	__asm {
		push yOffsetOfMuruengraidPlayer
		push xOffsetOfMuruengraidPlayer
		push ecx
		jmp dword ptr[dwMuruengraidPlayerRetn]
	}
}

int yOffsetOfMuruengraidClock = 26; int xOffsetOfMuruengraidClock = 400;
DWORD dwMuruengraidClockRetn = 0x00554FB6;
void __declspec(naked) ccMuruengraidClock() {
	__asm {
		push yOffsetOfMuruengraidClock
		push xOffsetOfMuruengraidClock
		push ecx
		jmp dword ptr[dwMuruengraidClockRetn]
	}
}

int yOffsetOfMuruengraidMonster = 50; int xOffsetOfMuruengraidMonster = 631;
DWORD dwMuruengraidMonsterRetn = 0x00554E18;
void __declspec(naked) ccMuruengraidMonster() {
	__asm {
		push yOffsetOfMuruengraidMonster
		push xOffsetOfMuruengraidMonster
		push ecx
		jmp dword ptr[dwMuruengraidMonsterRetn]
	}
}

// Job Name Hook - Simplified
void HookGetJobName() {
	typedef char* (_cdecl* _get_job_name_Type)(int nJob);
	static auto original_get_job_name = reinterpret_cast<_get_job_name_Type>(0x004A77EF);
	_get_job_name_Type hook = [](int nJob) -> char* {
		auto sResult = original_get_job_name(nJob);
		switch (nJob) {
		case 113: return (char*)"Supreme Warlord";
		case 123: return (char*)"Radiant Aegis";
		case 133: return (char*)"Umbral Reaver";
		case 213: return (char*)"Infernal Alchemist";
		case 223: return (char*)"Stormborn Arcanist";
		case 233: return (char*)"Divine Sanctifier";
		case 313: return (char*)"Skyborne Ranger";
		case 323: return (char*)"Endless Sharpshooter";
		case 413: return (char*)"Shadow Sovereign";
		case 423: return (char*)"Umbral Dancer";
		case 513: return (char*)"Abyssal Marauder";
		case 523: return (char*)"Tempest Drake";
		}
		return sResult;
	};
	Memory::SetHook(true, reinterpret_cast<void**>(&original_get_job_name), hook);
}

void Client::QualityOfLife() {
	// Move & Attack Simultaneously
	Memory::WriteByte(0x0095F97A, 0xEB);
	Memory::WriteByte(0x0095F97A + 1, 0x59);
	Memory::WriteByte(0x009CBFB0, 0xEB);
	Memory::PatchNop(0x0094C3BB, 6);

	// Speed Cap Removal - 900 Max
	Memory::WriteValue(0x00780746, 900);
	Memory::WriteValue(0x008c4287, 900);
	Memory::WriteValue(0x0094D91F, 900);

	// Mount Speed Cap Removal
	Memory::WriteValue(0x0094D7EE + 1, 900); // CUserLocal::SetShoeAttr
	Memory::WriteValue(0x008C41E1 + 1, 900); // CUIStatDetail::Draw
	Memory::WriteValue(0x007AFDE7 + 1, 900); // CTamingMobTemplate::RegisterTamingMob

	// Ladder / Rope Climb Speed
	Memory::WriteValue(0x009CC6F9 + 2, 0x00C1CF80); // Switch Address
	Memory::WriteDouble(0x00C1CF80, 8.0); // Speed

	// Jump Attack for Mages / Ranged classes
	Memory::WriteByteArray(0x009539FA, { 0xEB, 0x0F });
	Memory::WriteByteArray(0x009559E5, { 0xEB, 0x2E });

	// Remove Whack from Ranged Weapons
	Memory::WriteByte(0x009516C2, 0xE9);
	Memory::WriteByte(0x009516C2 + 1, 0xc8);
	Memory::WriteByte(0x009516C2 + 2, 0xfc);
	Memory::WriteByte(0x009516C2 + 3, 0xff);
	Memory::WriteByte(0x009516C2 + 4, 0xff);

	// Tubi
	Memory::FillBytes(0x00485C01, 0x90, 2);
	Memory::FillBytes(0x00485C21, 0x90, 2);
	Memory::FillBytes(0x00485C32, 0x90, 2);

	// Allow password length beyond 12 (20 is set)
	Memory::WriteByte(0x00620F43 + 2, 20); // make the packet sendable
	Memory::WriteInt(0x00620A21 + 3, 20); // input limit

	// Cash Item Permissions (Storage, Drop, Trade)
	Memory::PatchNop(0x007C6EF7, 6); // Storage 1
	Memory::PatchNop(0x007C6F03, 6); // Storage 2
	Memory::PatchNop(0x004F350C, 6); // Drop 1
	Memory::PatchNop(0x004F351E, 6); // Drop 2
	Memory::PatchNop(0x004F3FB8, 6); // Trade 1
	Memory::PatchNop(0x004F3FC4, 6); // Trade 2

	// Allow PIC to be Typed
	Memory::FillBytes(0x0076F7DE, 0x90, 6);

	// World Map Centered
	wordMapX = (Client::m_nGameWidth - 666) / 2;
	wordMapY = (Client::m_nGameHeight - 524) / 2;
	Memory::CodeCave(wordMapUIcc, 0x009EB594, 13);

	// Remove: "You may not use this skill yet" message
	Memory::PatchNop(0x00967707, 12);

	// Remove: "You Must Catch Your Breath..."
	Memory::WriteByte(0x00452316, 0x7C);

	// Remove: Gender Checks on Gear
	Memory::PatchNop(0x00460AED, 2);

	// Remove: "Too much chatting..."
	Memory::WriteByte(0x00490651, 0xEB);
	Memory::WriteByte(0x00490652, 0x1D);

	// Remove: "Repeating the same line..."
	Memory::WriteByte(0x00490607, 0xEB);
	Memory::WriteByte(0x00490609, 0x27);

	// Remove: Block of saying the same line 3 times
	Memory::WriteByte(0x004905EB, 0xEB);
	Memory::WriteByte(0x004CAA09, 0xEB);
	Memory::WriteByte(0x004CAA84, 0xEB);

	// Remove: Craft time from Maker
	Memory::WriteByte(0x00826F92 + 2, 0x08);
	Memory::WriteByte(0x00826F92 + 3, 0x01);
	Memory::WriteByte(0x00826F92 + 4, 0x00);
	Memory::WriteByte(0x00826F92 + 5, 0x00);

	// Move Pet Behind Player
	Memory::WriteByte(0x0070451B + 2, 1);

	// Monster card text skip
	Memory::WriteByteArray(0x00A0829D, { 0x83, 0xC4, 0x04, 0x90, 0x90 });

	// Class-Specific QoL
	// Aran
	Memory::WriteInt(0x0094BDC8 + 1, 0x13B8); // Combo uptime
	Memory::WriteInt(0x00960708 + 1, 0x13B8);
	Memory::WriteInt(0x0096095B + 1, 0x13B8);
	Memory::WriteByte(0x007669D6 + 2, 0x09); // PDD/MDD buff
	Memory::WriteInt(0x00960581 + 3, Client::m_nGameWidth - 42); // UI Position
	Memory::WriteInt(0x00960839 + 1, Client::m_nGameWidth - 42);
	Memory::WriteInt(0x00960C67 + 1, Client::m_nGameWidth - 10);
	Memory::WriteInt(0x00960DED + 1, Client::m_nGameWidth - 10);
	Memory::WriteByteArray(0x00951EEF, { 0xE9, 0xAD, 0x00, 0x00, 0x00, 0x90 });

	// Warrior
	Memory::WriteByteArray(0x0078F6B0 + 2, { 0x68, 0xE8, 0xAF, 0x00 }); // Axe/BW multipliers
	Memory::WriteByteArray(0x008C2DFD + 2, { 0x68, 0xE8, 0xAF, 0x00 });
	Memory::WriteByteArray(0x008C2C56 + 2, { 0x48, 0xE8, 0xAF, 0x00 });
	Memory::WriteByteArray(0x0078F24A + 2, { 0x48, 0xE8, 0xAF, 0x00 });
	Memory::PatchNop(0x00958803, 2); // PowerGuard fixes
	Memory::PatchNop(0x00958805, 3);
	Memory::PatchNop(0x00958816, 11);
	Memory::PatchNop(0x009593AE, 3);
	Memory::WriteByte(0x0095795E, 0x83); // Instant FA
	Memory::WriteByte(0x0095795E + 1, 0xC0);
	Memory::WriteByte(0x0095795E + 2, 0x00);
	Memory::WriteByte(0x00952EF9 + 2, 0x64); // Rush CD
	Memory::WriteByte(0x00952EF9 + 3, 0x00);
	Memory::PatchNop(0x00950B58, 6); // Rush in Air
	Memory::PatchNop(0x00950B63, 6);
	Memory::PatchNop(0x00950B6E, 6);
	Memory::FillBytes(0x00952E2F, 0x90, 6); // Rush no target
	Memory::FillBytes(0x0096C554, 0x90, 4); // Magnet static enemies

	// Thieves
	Memory::WriteByte(0x00951347 + 1, 0x1C); // Assaulter no target
	Memory::WriteValue(0x00950B4D + 2, 0x00950C53 - (0x00950B4D + 6)); // Boomerang Step in air
	Memory::WriteByteArray(0x00950D95, { 0x74, 0x2A }); // Boomerang Step edge
	Memory::FillBytes(0x0094F6AB, 0x90, 6); // Pots in Darksight
	Memory::WriteByte(0x0096953E, 0xEB); // Assassinate no DS
	Memory::WriteByte(0x00952D9B, 0xEB);
	Memory::WriteByteArray(0x0078EDCE, { 0xE9, 0xEE, 0x00, 0x00, 0x00, 0x90 });
	Memory::WriteByte(0x00790107, 0xEB);
	Memory::WriteByte(0x00790296, 0xEB);
	Memory::WriteByteArray(0x00950B42, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
	Memory::WriteInt(0x00951A32 + 1, 12);
	Memory::CodeCave(PositionShadowPartnerDamageSkill, dwSP, 5); // Shadow Partner dmg fix

	// Mages
	Memory::PatchNop(0x00957C2D, 6); // Mid-air teleport
	Memory::CodeCave(BigBang, dwBB, 5); // Big Bang charge removal
	Memory::CodeCave(BigBang2, dwBB2, 5);
	Memory::CodeCave(BigBang3, dwBB3, 5);
	Memory::WriteByteArray(0x0075C004, { 0xEB, 0x00 });
	Memory::WriteInt(0x00955EF0 + 1, rangeCL); // CL Range
	Memory::WriteInt(0x006788EE + 2, 275);
	Memory::WriteInt(0x006788F6 + 2, -275);
	Memory::CodeCave(CLBounceBack, dwCL, 5);
	Memory::CodeCave(CLBounceBack2, dwCL2, 5);

	// Pirates
	Memory::CodeCave(CorkscrewBlow, dwCB, 5); // Corkscrew charge removal
	Memory::WriteValue(0x00936B2D + 6, 28); // Battleship speed
	Memory::CodeCave(RecoilShotLowerCD, dwRecoilShot, 5); // Recoil Shot CD
	Memory::FillBytes(0x0095364B, 0x90, 2);
	Memory::WriteByte(0x009CC11F, 0xEB); // Battleship rope climb

	// Archers
	Memory::CodeCave(PA, dwPA, 5); // Piercing charge removal
	Memory::PatchNop(0x00668DDF, 27); // Snipe mob show
	Memory::WriteValue(0x0078E4D6 + 1, 3222222); // Snipe calc skip
	Memory::WriteByteArray(0x0078E4E1, { 0xE9, 0x61, 0x01, 0x00, 0x00, 0x90 });

	// Miscellaneous
	Memory::SetHook(true, reinterpret_cast<void**>(&_CItemInfoEQUIPITEMIsAbleToStickWithWeapon), CItemInfoEQUIPITEMIsAbleToStickWithWeapon_Hook);
	Memory::CodeCave(HairFaceIdUncap1, dwHairFaceUncap1, dwHairFaceUncapNOPs);
	Memory::CodeCave(HairFaceIdUncap2, dwHairFaceUncap2, dwHairFaceUncapNOPs);

	// Uncap MobStat
	Memory::WriteValue(0x0067DD1D + 1, 999999);
	Memory::WriteValue(0x00793499 + 1, 999999);
	Memory::WriteValue(0x00793107 + 1, 999999);
	Memory::WriteValue(0x007926DD + 1, 999999);
	Memory::WriteValue(0x0077E215 + 1, 999999);
	Memory::WriteValue(0x00780620 + 1, 999999);

	// UI & Misc
	/*Memory::CodeCave(ccMoreGainMsgs, 0x008DB4BE, 0);
	Memory::CodeCave(ccMuruengraidPlayer, 0x00554A11, 2);
	Memory::CodeCave(ccMuruengraidClock, 0x00554FAF, 2);
	Memory::CodeCave(ccMuruengraidMonster, 0x00554E11, 2);*/

	// 5th Job
	Memory::FillBytes(0x008C5AFC, 0x90, 6); // Patch job name check
	Memory::WriteInt(0x00BE2C68, 0x06); // Tabs count
	HookGetJobName();
}

#pragma endregion