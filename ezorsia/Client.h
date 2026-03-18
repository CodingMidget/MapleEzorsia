#pragma once
class Client
{
public:
	static void ApplyMods();
	static void EnableNewIGCipher();
	static void UpdateLogin();
	static void UpdateResolution();
	static void ExpandedUI();
	static void QuickSlot();
	static void CustomSkills();
	static void ExistingSkills();
	static void QualityOfLife();
	static void ApplyDamageCap();
	static void PatchIP(const std::string& ip);

	static const int m_nIGCipherHash = 0xC65053F2;
	static int m_nGameHeight;
	static int m_nGameWidth;
	static double setDamageCap;
};