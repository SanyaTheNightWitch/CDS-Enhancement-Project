#pragma once
// Steam for the online co-op (steam.cpp): invites, and packets from player to player by Steam account instead of an address.
#include <winsock2.h>

#include <cstdint>
#include <string>
#include <vector>

namespace steam {
// A player reached through Steam is an address of this family: the account number instead of an IP address, no port.
constexpr unsigned short kFamily = 0xFE;
inline bool Is(const sockaddr_in& a) { return a.sin_family == kFamily; }

bool Start();                         // connects to the running Steam (once; tried again if it wasn't there)
const char* WhyNot();                 // after Start said no: for the screen
DWORD Ticks();                        // ms of the PC's own clock: in an online mission GetTickCount is the game's, which stands still in a pause
void Frame();                         // what Steam has to tell
struct Friend { uint64_t id; std::string name; bool here; };   // here: has this game open
std::vector<Friend> Friends();        // those who are online
enum Open { Invited, OfFriends, Everybody };
void Host(Open who);                  // a lobby that friends can be invited to, and that others may find
void SetOpen(Open who);               // who else gets in, from now on
void Tell(const char* key, const std::string& value);   // the host's: what the lobby says about the game, to whoever may see it
void Search(const char* version);     // lobbies open to everybody, and the friends' ones, that say this under "v"
bool Searching();
const std::vector<uint64_t>& Lobbies();                 // found so far
std::string Says(uint64_t lobby, const char* key);      // from another PC: anything
bool IsFriend(const sockaddr_in& player);
bool CanInvite();                     // it is there
bool Invite(uint64_t id);
uint64_t Accepted();                  // the lobby of an invite the player has accepted, once; 0 = none
void Join(uint64_t lobby);
enum class Joining { No, Yes, Done, Failed };
Joining State();                      // Done: peer is the host
sockaddr_in HostOfLobby();
std::string OwnName();                // this account's, in the menu's letters; "" without Steam
std::string NameOf(const sockaddr_in& player);
bool Relayed(const sockaddr_in& player);   // packets go by way of Steam's relays
void Leave();
void Send(const sockaddr_in& to, const void* p, int size);
int Receive(void* p, int size, sockaddr_in& from);   // 0 = nothing
}  // namespace steam
