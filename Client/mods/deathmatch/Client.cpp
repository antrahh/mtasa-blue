/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto v1.0
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        mods/deathmatch/Client.cpp
 *  PURPOSE:     Module entry point
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include "StdInc.h"
#include "SharedUtil.Memory.h"
#include <mutex>

namespace
{
    CClient*       g_pClient = nullptr;
    std::mutex     g_clientMutex;
    std::once_flag g_memHandlerOnce;
}

MTAEXPORT CClientBase* __cdecl InitClient(void)
{
    std::lock_guard<std::mutex> lock(g_clientMutex);

    // Eventually create a client base interface
    if (!g_pClient)
    {
        std::call_once(g_memHandlerOnce, []() {
            SetMemoryAllocationFailureHandler();
        });

        g_pClient = new CClient;
    }

    return g_pClient;
}

MTAEXPORT void __cdecl ShutdownClient(void)
{
    std::lock_guard<std::mutex> lock(g_clientMutex);

    if (g_pClient)
    {
        delete g_pClient;
        g_pClient = nullptr;
    }
}

BOOL WINAPI DllMain(HINSTANCE hModule, DWORD dwReason, PVOID pvReserved)
{
    UNREFERENCED_PARAMETER(hModule);

    switch (dwReason)
    {
        case DLL_PROCESS_ATTACH:
        {
            DisableThreadLibraryCalls(hModule);
            return TRUE;
        }

        case DLL_PROCESS_DETACH:
        {
            // Make sure the client is destroyed upon destruction
            if (pvReserved == nullptr)
            {
                ShutdownClient();

                // Dump any memory leaks we might've had and return
                DumpUnfreed();
            }

            return TRUE;
        }
    }

    return FALSE;
}
