# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project overview

A multi-room TCP chat application written in C++17 for Linux, split into three components:

- **Server-Side/** — epoll-based, multithreaded chat server (binary: `bin/chatserver`, listens on port 5000)
- **Client-Side/** — interactive console client (binary: `bin/chatclient`, connects to `127.0.0.1:5000`)
- **SocketUtility/** — shared library code (packet framing, serialization, request/response DTOs, console I/O) used by both client and server

## Build commands

Each of Server-Side and Client-Side has its own Makefile that also compiles `../SocketUtility/src/*.cpp`.

```sh
# Build server
cd Server-Side && make        # produces bin/chatserver

# Build client
cd Client-Side && make        # produces bin/chatclient

# Clean
make clean                    # removes bin/ (run from either directory)
```

There is no test suite or linter configured. To run end-to-end: start `bin/chatserver` first, then run one or more `bin/chatclient` instances.

## Architecture

### Networking / protocol (SocketUtility)

All communication is binary, framed with a fixed `PacketHeader` (`SocketUtility/include/PacketHeader.hpp`: `version`, `payloadType`, `payloadSize`) followed by a payload of `payloadSize` bytes (`Packet.hpp`).

- `PacketSerializer::SendPacket`/`ReceivePacket` — read/write a full `Packet` over a socket using `SocketUtils::SendAll`/`RecvAll`.
- `PacketSender::Send<T>(socketFd, PacketType, T)` / `PacketReceiver::Receive<T>(socketFd, PacketType, T&)` — typed helpers that serialize a DTO via `BinaryWriter`/`BinaryReader` and wrap it in a `Packet` with the given `PacketType`.
- DTOs (e.g. `AuthRequest`, `AuthResponse`, `CreateRoomRequest`, `JoinRoomRequest`, `SendMessageRequest`, `GetMessageHistoryRequest`, `ApproveSubscriberRequest`, `Room`, `ChatMessage`, `Response.hpp`'s `CResponse`/`CDataResponse<T>`) all implement `Serialize(BinaryWriter&)` and a static `Deserialize(BinaryReader&)`.
- `PacketType` (SocketUtility/include/PacketType.hpp) is the single enum of message types shared by client and server — when adding a new request/response, add a value here first.
- `CResponse` / `CDataResponse<T>` (Response.hpp) are the generic result wrappers used by most service calls (`RESPONSE_STATUS`: SUCCESS/WARNING/FAILURE/INFO/HEADER plus a message, optionally with a typed `m_data` payload).

### Server (Server-Side)

`CChatServer` (ChatServer.hpp/.cpp) owns the event loop:
1. Creates a non-blocking listening socket and registers it with `CEpollManager` (epoll wrapper, EPollManager.hpp/.cpp).
2. `Run()` loops on `epollManager.Wait()`, accepting new connections, detecting disconnects (EPOLLHUP/EPOLLERR), and dispatching readable sockets to `HandleIncomingPacket`.
3. Each incoming packet is deserialized via `PacketSerializer::ReceivePacket` and routed by `RequestDispatcher::RouteRequest`, which switches on `PacketType` and delegates to the relevant service.
4. A `CThreadPool` (4 workers) exists for offloading work (Job.hpp/ThreadPool.cpp).

Core services, all constructed/owned by `CChatServer` and wired into `RequestDispatcher`:
- **AuthService** — in-memory user store (`m_users`), signup/signin, room membership tracking, subscriber-role request/approval workflow.
- **SessionManager** — maps usernames <-> socket fds and tracks each socket's active room (`m_socketToActiveRoom`). Used to resolve "who is this socket" and "what room are they in" for every authenticated request.
- **RoomService** — in-memory room registry (`m_rooms`, seeded with room id 1 = "Lobby"), create/get/list/delete rooms.
- **MessageService** — per-room message history (`m_roomMessages`), saves and broadcasts chat messages to online room members, and serves paginated message history (`GET_MESSAGE_HISTORY`, with `MESSAGE_HISTORY_DIRECTION` for prev/next paging).

All server-side state is in-memory (no database/persistence) and guarded by per-service `std::mutex`es; `RequestDispatcher` also holds its own dispatch mutex.

### Client (Client-Side)

`ClientApp` (ClientApp.hpp/.cpp) connects to the server, performs `AUTH_REQUEST`/`AUTH_RESPONSE` (signup or signin), then branches into a role-specific menu loop based on the returned `USER_ROLE` (MEMBER, SUBSCRIBER, ROOT_ADMIN — UserRole.hpp):

- `MemberHandler` — create/join/list rooms, list online users, request subscriber role, send/receive messages and page through history within a joined room.
- `RootAdminHandler` — view and approve pending subscriber-role requests.

Menu option enums and their display arrays (`g_arrMemberMenuOptions`, `g_arrSubscriberMenuOptions`, `g_arrRootAdminMenuOptions`) live in `ClientApp.hpp` and must stay in sync (enum values are 1-based and index into the arrays via `ConsoleIO::GetMenuChoice`).

### Roles

`USER_ROLE`: MEMBER -> SUBSCRIBER -> ROOT_ADMIN. Members can request promotion to SUBSCRIBER (`REQUEST_SUBSCRIBER_ROLE`); a ROOT_ADMIN reviews pending requests (`GET_SUBSCRIBER_REQUESTS`) and approves them (`APPROVE_SUBSCRIBER_REQUEST`), handled in `AuthService`.

## Conventions

- Classes mix `CXxx` (e.g. `CResponse`, `CChatServer`, `CThreadPool`, `CEpollManager`) and plain `Xxx` naming (e.g. `AuthService`, `SessionManager`, `RoomService`) — match whichever a file already uses.
- DTOs and protocol types live in `SocketUtility/include`, server-only logic in `Server-Side/include` and `Server-Side/src`, client-only logic in `Client-Side/include` and `Client-Side/src`.
- New request/response message types require: a `PacketType` entry, a request/response DTO header in `SocketUtility/include` with `Serialize`/`Deserialize`, a case in `RequestDispatcher::RouteRequest`, and corresponding client-side send/receive calls.
