#include "GameCVars.h"
#include <CrySystem/ConsoleRegistration.h>

// game related cvars must start with an g_
// game server related cvars must start with sv_
// game client related cvars must start with cl_
// no other types of cvars are allowed to be defined here!
void SCVars::InitCVars(IConsole * pConsole)
{
	REGISTER_CVAR(g_godMode, 0, VF_CHEAT, "God Mode");
	REGISTER_CVAR(g_weaponDebugHits, 0, VF_CHEAT, "Draws weapon shot traces and impact points for a few seconds (0 = off, 1 = on)");
	REGISTER_CVAR(g_weaponAlwaysAim, 0, VF_CHEAT, "Keeps aiming without holding alt fire, to tune the Aim properties of a weapon (0 = off, 1 = on)");
}

void SCVars::InitCCmds(IConsole * pConsole)
{
	REGISTER_COMMAND("kill", CmdKill, VF_RESTRICTEDMODE, "Kills the player.");
}

void SCVars::CmdKill(IConsoleCmdArgs * pArgs)
{
	CryLogAlways("TEST!!!!!!!");
}