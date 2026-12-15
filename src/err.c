/*
 * Copyright (C) 2022 Sergey Zubarev, info@js-labs.org
 *
 * This file is a part of ZV framework.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "zv/err.h"

#if defined(_WIN32)

#include <WinSock2.h>

int zv_get_errno(void) { return WSAGetLastError(); }
void zv_set_errno(int code) { WSASetLastError(code); }
int zv_errno_is_eagain(int code) { return (code == WSAEWOULDBLOCK); }

#else

#include <errno.h>

int zv_get_errno(void) { return errno; }
void zv_set_errno(int code) { errno = code; }
int zv_errno_is_eagain(int code) { return (code == EAGAIN); }

#endif
