// Asks Steam for the member limit of this object's lobby; 0 without Steam or a lobby id.

#include "Unk_009c1a58.h"

int Unk_009c1a58::GetLobbyMemberLimit()
{
    ISteamMatchmaking* matchmaking = SteamMatchmaking();
    if (matchmaking != 0 && m_lobbyId.IsLobby())
        return matchmaking->GetLobbyMemberLimit(m_lobbyId);
    return 0;
}
