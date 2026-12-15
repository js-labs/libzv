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

#if !defined(ZV_ERR_H)
#define ZV_ERR_H

#include "zv/export.h"

#define ZV_ERR_INVAL   -10
#define ZV_ERR_NOMEM   -11

#define ZV_TIMER_MGR_ERR_ID_IN_USE -100
#define ZV_TIMER_MGR_ERR_NOT_FOUND -101

#if defined(__cplusplus)
extern "C" {
#endif

ZV_EXPORT int zv_get_errno(void);
ZV_EXPORT void zv_set_errno(int code);
ZV_EXPORT int zv_errno_is_eagain(int code);

#if defined(__cplusplus)
}
#endif

#endif /* !defined(ZV_ERR_H) */
