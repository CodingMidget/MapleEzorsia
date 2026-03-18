#include "stdafx.h"
#include "BodyRelMove.h"
#include <unordered_map>

std::unordered_map<unsigned int, chair_data_t> g_pChairData;

uintptr_t g_pCItemInfo = 0x00BE78D8;
typedef IWzProperty* (__thiscall* CItemInfo__GetItemInfo_t)(uintptr_t ecx, IWzProperty** result, const int nItemID);
auto _CItemInfo__GetItemInfo = reinterpret_cast<CItemInfo__GetItemInfo_t>(0x005DA83C);

typedef void(__thiscall* CUser__SetActivePortableChair_t)(CUser* ecx, int nItemID);
auto _CUser__SetActivePortableChair = reinterpret_cast<CUser__SetActivePortableChair_t>(0x0093C7C3);

typedef void(__thiscall* CUser__Update_t)(CUser* ecx);
auto _CUser__Update = reinterpret_cast<CUser__Update_t>(0x00930B27);

typedef void(__thiscall* CAvatar__PrepareActionLayer_t)(CAvatar* ecx, int nActionSpeed, int nWalkSpeed, int bKeyDown);
auto _CAvatar__PrepareActionLayer = reinterpret_cast<CAvatar__PrepareActionLayer_t>(0x00453AD1);

// Class Member Implementations
CUser* CAvatar::GetUser()
{
	return reinterpret_cast<CUser*>(reinterpret_cast<uintptr_t>(this) - 0x88);
}

unsigned int CAvatar::GetCharacterID()
{
	return this->GetUser()->m_dwCharacterId();
}

CAvatar* CUser::GetAvatar()
{
	return reinterpret_cast<CAvatar*>(reinterpret_cast<uintptr_t>(this) + 0x88);
}

bool CUser::IsLeft()
{
	return (this->m_nMoveAction() & 1) > 0;
}

// Utility Functions
IWzProperty* get_item_info(const int nItemID)
{
	IWzProperty* pResult = nullptr;
	_CItemInfo__GetItemInfo(g_pCItemInfo, &pResult, nItemID);
	return pResult;
}

void update_user_body_origin(const chair_data_t& pChairData, IWzVector2D* pBodyOrigin)
{
	if (pBodyOrigin != nullptr)
	{
		// raw_RelMove uses _variant_t for time and type. 0 for immediate.
		pBodyOrigin->raw_RelMove(pChairData.m_nBodyRelMoveX, pChairData.m_nBodyRelMoveY, _variant_t(0L), _variant_t(0L));
	}
}

// Hooks
void __fastcall hook_CUser__Update(CUser* ecx, void* edx)
{
	_CUser__Update(ecx);

	auto it = g_pChairData.find(ecx->m_dwCharacterId());
	if (it != g_pChairData.end())
	{
		auto& pChairData = it->second;
		if (!pChairData.m_bFirstCall)
		{
			update_user_body_origin(pChairData, ecx->GetAvatar()->m_pBodyOrigin());
		}
		pChairData.m_bFirstCall = false;
	}
}

void __fastcall hook_CAvatar__PrepareActionLayer(CAvatar* ecx, void* edx, int nActionSpeed, int nWalkSpeed, int bKeyDown)
{
	_CAvatar__PrepareActionLayer(ecx, nActionSpeed, nWalkSpeed, bKeyDown);

	auto it = g_pChairData.find(ecx->GetCharacterID());
	if (it != g_pChairData.end())
	{
		auto& pChairData = it->second;
		if (!pChairData.m_bFirstCall)
		{
			update_user_body_origin(pChairData, ecx->m_pBodyOrigin());
		}
		pChairData.m_bFirstCall = false;
	}
}

void __fastcall hook_CUser__SetActivePortableChair(CUser* ecx, void* edx, int nItemID)
{
	_CUser__SetActivePortableChair(ecx, nItemID);

	if (nItemID != 0)
	{
		int nBodyRelMoveX = 0;
		int nBodyRelMoveY = 0;
		auto pItemInfo = get_item_info(nItemID);

		if (pItemInfo != nullptr)
		{
			auto pBodyRelMove = pItemInfo->get_item<IWzVector2D*>(L"bodyRelMove");
			if (pBodyRelMove != nullptr)
			{
				nBodyRelMoveX = pBodyRelMove->get_x();
				nBodyRelMoveY = pBodyRelMove->get_y();
			}
		}

		// adjust based on facing direction
		if (!ecx->IsLeft())
		{
			nBodyRelMoveX *= -1;
		}

		g_pChairData[ecx->m_dwCharacterId()] = chair_data_t(nBodyRelMoveX, nBodyRelMoveY);
		update_user_body_origin(g_pChairData[ecx->m_dwCharacterId()], ecx->GetAvatar()->m_pBodyOrigin());
	}
	else
	{
		g_pChairData.erase(ecx->m_dwCharacterId());
	}
}

void BodyRelMove::Hook()
{
	Logger::Info("Hooking BodyRelMove features...");
	Memory::SetHook(true, reinterpret_cast<void**>(&_CUser__Update), hook_CUser__Update);
	Memory::SetHook(true, reinterpret_cast<void**>(&_CAvatar__PrepareActionLayer), hook_CAvatar__PrepareActionLayer);
	Memory::SetHook(true, reinterpret_cast<void**>(&_CUser__SetActivePortableChair), hook_CUser__SetActivePortableChair);
}
