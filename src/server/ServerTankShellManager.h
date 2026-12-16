//
// Created by azrotho on 16/12/2026.
//

#ifndef STANK_SERVERTANKSHELLMANAGER_H
#define STANK_SERVERTANKSHELLMANAGER_H
#include <map>
#include <gf/Id.h>

#include "ServerTankShell.h"


class ServerTankShellManager {
	public:
	ServerTankShellManager();
	std::map<gf::Id, ServerTankShell> serverTankShells;
};


#endif //STANK_SERVERTANKSHELLMANAGER_H
