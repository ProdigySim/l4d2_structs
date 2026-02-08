#ifndef _INCLUDE_DIRECTOR_H_
#define _INCLUDE_DIRECTOR_H_

#include "typestuff.h"
#include "director_vtables.h"
#include "timers.h"
#include "util.h"
#include "handle.h"

// 1128 bytes
struct CDirectorItemManager {
	CDirectorItemManager_vtable * vptr;
	char unknown[1124];
};

// 92 bytes
struct CDirectorMusicBanks {
	CDirectorMusicBanks_vtable * vptr;
	char unknown[88];
};

// 76 bytes
struct CDirectorSessionManager {
	CDirectorSessionManager_vtable * vptr;
	char unknown[72];
};

enum CustomFinaleStageType {
	CFST_PANIC = 0,
	CFST_TANK = 1,
	CFST_DELAY = 2,
	CFST_ONSLAUGHT = 3,
};

// Actual name used by l4d2
enum FinaleStageType {
	FINALE_HORDE_ATTACK_1 = 0,
	FINALE_DELAY_PRE_HALFTIME = 1,
	FINALE_HALFTIME_BOSS = 2,
	FINALE_HORDE_ATTACK_2 = 3,
	FINALE_DELAY_PRE_FINAL_TANK = 4,
	FINALE_FINAL_TANK = 5,
	FINALE_HORDE_ESCAPE = 6,
	FINALE_CUSTOM_PANIC = 7,
	FINALE_CUSTOM_TANK = 8,
	FINALE_CUSTOM_SCRIPTED = 9,
	FINALE_CUSTOM_DELAY = 10,
	FINALE_GAUNTLET_START = 11,
	FINALE_GAUNTLET_HORDE = 12,
	FINALE_GAUNTLET_HORDE_BONUSTIME = 13,
	FINALE_GAUNTLET_BOSS_INCOMING = 14,
	FINALE_GAUNTLET_BOSS = 15,
	FINALE_GAUNTLET_ESCAPE = 16	
};

enum FinaleType_t {
	FINALETYPE_STANDARD = 0,
	FINALETYPE_GAUNTLET = 1, // parish finale
	FINALETYPE_CUSTOM = 2, // uses script
	FINALETYPE_PANICEVENT = 3, // map-invoked panic event.
	FINALETYPE_SCAVENGE = 4,
	FINALETYPE_NONE = 5
};

enum PanicEventStage {
	STAGE_INITIAL_DELAY = 0,
	STAGE_MEGA_MOB = 1,
	STAGE_WAIT_FOR_COMBAT_TO_END = 2,
	STAGE_PAUSE = 3,
	STAGE_DONE = 4	
};

// 156 bytes
// new size 340 bytes
// INDIVIDUAL OFFSETS HAVE NOT BEEN UPDATED/VERIFIED FOR v2125
struct CDirectorScriptedEventManager {
	FinaleType_t m_FinaleType; // 0x00 should have some sort of enum, 5==no script
	FinaleStageType m_CurrentFinaleStage; // 0x04 there are 16 valid values
	bool m_bUnknown8; // 0x08
	bool m_bNotifiedPlayersOfEscape; // 0x09
	char m_bFinaleTankInPlay; // 0x0A
	bool m_bSpawningFinaleTank; // 0x0B
	float m_fGauntletBossStartFlow; // 0x0C furthest survivor flow at the time of (starting) spawning the tank
	CountdownTimer m_FinaleStageDelayTimer; // 0x10
	float m_fNextGauntletMovementCheckpoint; // 0x1C if survivors reach this absolute flow distance before timer expires, they gain bonus time
	float m_fCurrentGauntletMovementBonus; // 0x20 extra time to be added between horde waves (script/cvar)
	CountdownTimer m_GauntletMovementTimer; // 0x24
	CountdownTimer m_GauntletBonusMovementTimer; // 0x30 counts down the extra time added between horde waves
	IntervalTimer m_CurrentStageStartTime; // 0x3C
	CustomFinaleStageType m_InitialFinaleStageType; // 0x44
	int m_iCurrentCustomFinaleStage; // 0x48
	int m_iCurrentCustomFinaleStageValue; // 0x4C
	char m_cCustomFinaleType; // 0x50 e.g. "[A|B|C|D]_CustomFinale1"
	CountdownTimer m_TankStageSpawnTimer; // 0x54 when elapsed, spawn tank.
	int m_iUnknown96;
	CountdownTimer m_MinimumStageTimeCoundtown; // 0x64
	bool m_bUnknown112; // 0x70
	bool m_bPanicEventInProgress; // 0x71
	PanicEventStage m_PanicEventStage; // 0x74
	CountdownTimer m_PostMobDelayTimer; // 0x78
	int m_iPendingPanicWaves; // 0x84
	int m_iWavesForPanicEvent; // 0x88
	bool m_bInSacrificeFinale; // 0x8C
	bool m_bSacrificeFinaleSucceeded; // 0x8D
	bool m_bSurvivorsWiped; // 0x8E
	CountdownTimer m_SacrificeEndScenarioTimer; // 0x90 initiates the end of the scenario after failure
};

// 92 bytes
struct CDirectorVersusMode {
	CDirectorVersusMode_vtable *vptr; // 0x00
	bool m_bVersusRoundInProgress; // 0x04
	bool m_bAreTeamsFlipped; // 0x05
	bool m_bTransitioning; // 0x06 still making shit up
	// alignment padding
	int m_iCampaignScores[2]; // 0x08
	int m_iOldCampaignScores[2]; // 0x10 Used when a Chapter Restart vote is called
	bool m_bChapterRestartInProgress; // 0x18 This is set to true during the map restart from a Chapter Restart vote
	// alignment padding here afaik
	CountdownTimer VersusStartTimer; // 0x1c Timer controlling saferoom door open, allowing PZ spawning.
	float m_fTankSpawnFlowPercent[2]; // 0x28 Tank spawn flow percent for rounds 1 and 2
	float m_fWitchSpawnFlowPercent[2]; // 0x30 Witch spawn flow percent for rounds 1 and 2
	bool m_bTankThisRound[2]; // 0x38 One for each round!
	bool m_bWitchThisRound[2]; // 0x3a One for each round!
	float m_fFinaleTravelCompletionValue; // 0x3c 5660 in CFinaleTrigger
	int m_iFinaleTriggerVar2; // 0x40 5656 in CFinaleTrigger
	bool m_bInFinaleMap; // 0x44
	int m_iNumMarkersReached; // 0x48
	int m_iMarkersCount; // 0x4c
	CountdownTimer UpdateMarkersTimer; // 0x50 Timer controlling when to check if survivors have passed markers. Normally set to 1s duration
};

// 160 bytes
struct CDirectorSurvivalMode {
	char unknown0[68]; // 0 -> 67
	CountdownTimer SurvivalSetupTimer; // 68 (gamedata) see: director_survival_setup_time, "#Survival_Spawn_Start_Warning"
	char unknown80[76]; // 80 -> 155
	int m_iSetupNotifyTime; // 156 (gamedata) countdown notify time for survival setup
};

// 104 bytes
struct CDirectorScavengeMode {
	bool m_bUnknown; // 0
	float m_flLastCanPouredTime; // 4
	bool m_bScavengeRoundInProgress; // 8
	bool m_bUnk2; // 9
	bool m_bAreTeamsSwapped; // 10
	bool m_bInOvertime; // 11
	bool m_bInOvertime2; // 12
	char padding13[3]; // 13
	CountdownTimer RoundSetupTimer; // 16 (see: scavenge_round_setup_time)
	CountdownTimer OvertimeGraceTimer; // 28 (see: scavenge_overtime_grace_time)
	int m_iMusicIntensityCheckpoint; // 40
	/* Everything beyond this point seems to be for Linear Scavenge (Follow The Liter)
	 And it's very hard for me to care about it.
	 Names are mostly bullshit but they almost seem to make sense. Best test would be to read
	 them during gameplay. */

/* // ERROR - SILVERSHOT
	CUTLVECTOR(CUTLVECTOR(CHandle)) m_scavengeClusterHandles; // 44
	CUTLVECTOR(int) m_custerCounts; // 64 yaoright.jpg
	float m_vecPourTargetOrigin[3]; // 84 point_prop_use_target's abs origin
	int m_iCurrentCluster; // 96
	int m_iNumClearedClusters; // 100
// */
};

// 8 bytes
// new size 412 bytes
// INDIVIDUAL OFFSETS HAVE NOT BEEN UPDATED/VERIFIED FOR v2125
struct CDirectorChallengeMode {
	bool m_ChallengeModeActive; // 0
	int m_hRescueTrigger; // 4 EHANDLE
};

// 1 byte
struct CDirectorTacticalServices {
	char unknown; // does this even exist? blah.
};


enum DirectorTempoState
{
	TEMPO_BUILDUP=0,
	TEMPO_SUSTAIN_PEAK=1,
	TEMPO_PEAK_FADE=2,
	TEMPO_RELAX=3
};

enum ScenarioRestartReason
{
	RESTART_FINALE_WON=3,
	RESTART_VERSUS_SOMETHING1=5,
	RESTART_VERSUS_FROMVOTE=7,
	RESTART_VERSUS_SOMETHING2=8,
	RESTART_SCAVENGE_ROUND=9, // Halftime or round end
	RESTART_SCAVENGE_ROUND_TIE=10, // exact tie (cans+time
	RESTART_VERSUS_CHANGELEVEL,
	RESTART_SCAVENGE_MATCH_FINISHED=12,
	RESTART_SCAVENGE_SOMETHING3=13,
	RESTART_SURVIVAL_ROUND1=14,
	RESTART_SURVIVAL_ROUND2=16,
	RESTART_MISSION_ABORTED=18,
};

// Lin: ~1620 bytes (updated for v2243, Linux offsets)
// Offsets verified against Left4DHooks gamedata
struct CDirector {
	CDirector_vtable * vptr; // 0
	char unknown4[84]; // 4
	int m_iTankSwapCount; // 88 (0x58) see: CDirector::UpdateTankSpawns() and CTerrorPlayer::UpdateZombieFrustration()
	char unknown92[68]; // 92
	bool m_bHasSurvivorLeftSafeArea; // 160
	bool m_bUknown161; // 161 set to 0 in CDirector::Reset()
	char padding162[2]; // 162
	int m_iFinaleEscapeState; // 164
	char unknown168[4]; // 168
	CountdownTimer TankProhibitionTimer; // 172 see director_tank_checkpoint_interval, director_tank_min/max_interval
	CountdownTimer TankLotteryEntryTimer; // 184
	CountdownTimer TankLotterySelectionTimer; // 196
	char unknown208[4]; // 208
	DirectorTempoState m_iTempoState; // 212
	CountdownTimer m_ChangeTempoTimer; // 216 Set to various values depending on current state, see CDirector::UpdateTempo()
	float m_flEndFadeFlowDistance; // 228 Highest survivor flow stored here on transition to PEAK_FADE

	// ===== 192-byte gap (v2243 vs older versions) =====
	char unknown232[48]; // 232 -> 279
	int m_iTankPassedCount; // 280 (gamedata, CDirector-relative)
	char unknown284[92]; // 284 -> 375
	CountdownTimer m_TankFrustrationGraceTimer1; // 376 see UpdateZombieFrustration: while active, tank pass delayed
	CountdownTimer m_TankFrustrationGraceTimer2; // 388 see UpdateZombieFrustration: second grace-period timer
	char unknown400[44]; // 400 -> 443

	// ===== GAMEDATA-CONFIRMED FIELDS =====
	int m_iWitchCount; // 444 (gamedata)
	int m_iTankCount; // 448 (gamedata)

	// Region 452-491: partially confirmed (40 bytes)
	char unknown452[24]; // 452 -> 475
	bool m_bTankInPlay; // 476 see UpdateZombieFrustration: must be nonzero for frustration to tick
	char unknown477[15]; // 477 -> 491

	// DEATH TIMERS — NOT shifted, confirmed by gamedata SmokerDeathTimer=500=base[1]
	IntervalTimer m_ClassDeathTimers[7]; // 492 (56 bytes) -> 547, ZC_NONE=0 through ZC_CHARGER=6
	IntervalTimer unknownITimer548; // 548
	IntervalTimer unknownITimer556; // 556

	// Region 564-659: unconfirmed (96 bytes)
	// ZombieGhostSpawnTimer, RestartScenarioTimer, EndScenarioTimer,
	// m_bInIntro, m_iScenarioExitReason and others from older struct
	// may reside here but exact layout unknown in v2243
	char unknown564[96]; // 564 -> 659

	// ===== FROM HERE: old struct +192 is reliable =====
	CountdownTimer MobSpawnTimer; // 660 (gamedata)
	CountdownTimer unknownCTimer672; // 672
	char unknown684[72]; // 684 -> 755
	CountdownTimer SmokerSpawnTimer; // 756 (gamedata)
	CountdownTimer BoomerSpawnTimer; // 768 (gamedata)
	CountdownTimer HunterSpawnTimer; // 780 (gamedata)
	CountdownTimer SpitterSpawnTimer; // 792 (gamedata)
	CountdownTimer JockeySpawnTimer; // 804 (gamedata)
	CountdownTimer ChargerSpawnTimer; // 816 (gamedata)
	CUTLVECTORFIXEDGROWABLE(CountdownTimer,3) m_pzSpawnTimers; // 828
	// 3*12 + 4 + 20 = 60
	char unknown888[12]; // 888
	float m_fMobSpawnSize; // 900
	char unknown904[4]; // 904
	float m_fMobSpawnInterval; // 908
	float m_fTankProhibitionInterval; // 912
	_DWORD m_iUnknown916; // 916 some kind of userid
	int m_iSelectedTankPlayerId; // 920
	int m_iNumReservedWanderers; // 924
	int m_iScavengeItemsRemaining; // 928
	char unknown932[4]; // 932
	IntervalTimer ElapsedMissionTimer; // 936 Should be timing playtime on this map
	float m_fCumulativeMissionTime; // 944 Add this to timer duration from above to get TotalElapsedMissionTime
	char m_sCurrentMap[0x20]; // 948
	CountdownTimer m_rescueCheckTimer; // 980 (gamedata) see rescue_interval cvar
	char unknown992[52]; // 992
	void * m_kvPopulationData; // 1044 KeyValues *
	char unknown1048[8]; // 1048
	int m_iMapNumber; // 1056 (gamedata: m_chapter) should be 0 indexed into current campaign
	int m_iSessionStartMapNumber; // 1060
	char unknown1064[24]; // 1064
	int m_iMissionWipes; // 1088 number of wipes on this mission (coop)
	ZombieClassType m_zThreatRoster[3]; // 1092 Threat roster for coop
	int m_iNextThreatIdx; // 1104 Which threat will be used next?
	char unknown1108[20]; // 1108
	CountdownTimer unknownCTimer1128; // 1128
	char unknown1140[96]; // 1140 "forbidden targets" starts here
	CountdownTimer unknownCTimer1236; // 1236
	float m_flUnknown1248; // 1248
	bool m_bUnknown1252; // 1252
	bool m_bIsFirstRoundFinished; // 1253
	bool m_bIsSecondRoundFinished; // 1254
	bool m_bUnknownJunk; // 1255
	CountdownTimer TransitionTimeoutTimer; // 1256
	char unknown1268[4]; // 1268
	int m_nFirstClassIndex; // 1272 (gamedata)
	char unknown1276[300]; // 1276 -> 1575
	CDirectorTacticalServices * TacticalServicesPtr; // 1576
	CDirectorItemManager * ItemManagerPtr; // 1580 (gamedata)
	CDirectorMusicBanks * MusicBanksPtr; // 1584 (gamedata)
	CDirectorSessionManager * SessionManagerPtr; // 1588 (gamedata)
	CDirectorScriptedEventManager * ScriptedEventManagerPtr; // 1592 (gamedata)
	CDirectorVersusMode * VersusModePtr; // 1596 (gamedata)
	CDirectorSurvivalMode * SurvivalModePtr; // 1600 (gamedata)
	CDirectorScavengeMode * ScavengeModePtr; // 1604 (gamedata)
	CDirectorChallengeMode * ChallengeModePtr; // 1608 (gamedata)
	char unknown1612[8]; // 1612
};

#endif //_INCLUDE_DIRECTOR_H_