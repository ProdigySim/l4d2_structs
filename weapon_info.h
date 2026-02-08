#ifndef _INCLUDE_WEAPON_INFO_H_
#define _INCLUDE_WEAPON_INFO_H_
#include "util.h"

struct CMeleeWeaponInfo {
	void * vptr;
	float m_fRefireDelay;
	char m_aViewModel[80];
	char m_aPlayerModel[80];
	char m_aAddonAttachment[80];
	float m_vAddonOffest[3]; 
	float  m_vAddonAngles[3]; 
	char m_aAnimPrefix[16];
	float m_fDamage;
	int m_iDamageFlags;
	int m_iRumbleEffect;
	bool m_bDecapitates;
	char m_aActivityIdle[80];
	char m_aActivityWalk[80];
	char m_aActivityRun[80];
	char m_aActivityCrouchIdle[80];
	char m_aActivityCrouchWalk[80];
	char m_aActivityCrouchWalk2[80]; // possibly run + walk animations
	char m_aActivityIdleInjured[80];
	char m_aActivityWalkInjured[80];
	char m_aActivityRunInjured[80];
	char m_aActivityIdleCalm[80];
	char m_aActivityWalkCalm[80];
	char m_aActivityRunCalm[80];
	char m_aActivityJump[80];
	char m_aActivityDeploy[80];
	char m_aActivityShove[80];
	char SoundData[20][80]; // 1501
	// 3101: 3 bytes should be padding 
	CUTLVECTOR(char *) PrimaryAttacks; //3104  char[48]
	CUTLVECTOR(char *) SecondaryAttacks; //3124  char[48]
	int m_iPlayerAnimEvent; // 3144
	float m_fWeaponIdleTime; // 3148
	char src[80]; // 3152 name of the melee weapon
};

// CTerrorWeaponInfo
// Offsets from Left4DHooks gamedata (Linux, v2243)
// Source: CTerrorWeaponInfo::Parse, CCSWeaponInfo::Parse, FileWeaponInfo_t::Parse
// ~3164 bytes
struct CTerrorWeaponInfo {
	void * vptr;                         // 0
	char unknown4[340];                  // 4
	int m_iBucket;                       // 344
	char unknown348[4];                  // 348
	int m_iClipSize;                     // 352
	char unknown356[4];                  // 356
	int m_iDefaultClipSize;              // 360
	char unknown364[1828];               // 364
	float m_fMaxPlayerSpeed;             // 2192
	int m_iWeaponType;                   // 2196
	char unknown2200[308];               // 2200
	int m_iDamage;                       // 2508
	float m_fRange;                      // 2512
	float m_fRangeModifier;              // 2516
	int m_iBullets;                      // 2520
	float m_fCycleTime;                  // 2524
	char unknown2528[520];               // 2528
	int m_iTier;                         // 3048
	char unknown3052[24];                // 3052
	float m_fVerticalPunch;              // 3076
	float m_fHorizontalPunch;            // 3080
	char unknown3084[4];                 // 3084
	float m_fSpreadPerShot;              // 3088
	float m_fMaxSpread;                  // 3092
	float m_fSpreadDecay;                // 3096
	float m_fMinDuckingSpread;           // 3100
	float m_fMinStandingSpread;          // 3104
	float m_fMinInAirSpread;             // 3108
	float m_fMaxMovementSpread;          // 3112
	float m_fScatterPitch;               // 3116
	float m_fScatterYaw;                 // 3120
	char unknown3124[4];                 // 3124
	float m_fReloadDuration;             // 3128
	char unknown3132[12];                // 3132
	int m_iPenetrationNumLayers;         // 3144
	float m_fPenetrationPower;           // 3148
	float m_fPenetrationMaxDist;         // 3152
	float m_fCharPenetrationMaxDist;     // 3156
	float m_fGainRange;                  // 3160
};

#endif