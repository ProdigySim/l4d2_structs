#ifndef _INCLUDE_INFERNO_H_
#define _INCLUDE_INFERNO_H_

// CInferno - fire entity (molotov fire, etc.)
// Inherits from CBaseEntity
// Only gamedata-confirmed fields are included
struct CInferno
{
	void *vptr; // 0
	char unknown4[2976]; // 4 -> 2979
	int m_maxFlames; // 2980 (gamedata) see: CInferno::CreateFire, cmp'd against 64
};

#endif // _INCLUDE_INFERNO_H_
