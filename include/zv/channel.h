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

#if !defined(ZV_CHANNEL_H)
#define ZV_CHANNEL_H

#include "zv/export.h"
#include "zv/os_socket.h"

#if defined(__cplusplus)
extern "C" {
#endif

typedef struct zv_loop_s zv_loop_t;
typedef struct zv_buffer_cache_s zv_buffer_cache_t;
typedef struct zv_channel_s zv_channel_t;

/*
 * Creates a channel for a connected socket. The channel is not started:
 * call zv_channel_start() to begin reading from the socket.
 *
 * Returns the channel on success, or NULL on failure.
 * On success the channel takes ownership of the socket and closes it
 * when the channel is released with zv_channel_release().
 * On failure the socket is left open and still belongs to the caller,
 * who is responsible for closing it.
 */
ZV_EXPORT zv_channel_t * zv_channel_create(
    zv_loop_t * loop,
    zv_buffer_cache_t * buffer_cache,
    zv_socket_t sockfd,
    void (*input_handler)(zv_channel_t*, const void *, size_t),
    void (*close_handler)(zv_channel_t*),
    void * extra_data
);

/*
 * Starts a channel created by zv_channel_create(): the channel begins
 * reading from the socket and passing received data to the input handler.
 *
 * Must be called once per channel.
 *
 * Returns 0 on success, or -1 if the loop is being stopped.
 * If the function failed, the channel is not started and the only function
 * allowed to be called for it is zv_channel_release(), which closes
 * the socket and frees the channel. Calling any other channel function
 * leads to undefined behavior.
 */
ZV_EXPORT int zv_channel_start(zv_channel_t * channel);

/*
 * Initiates an asynchronous, graceful close of a started channel.
 *
 * The function returns immediately; the close completes later on the loop:
 *  - the channel stops reading from the socket;
 *  - data already queued for sending is still flushed to the peer;
 *  - data already received but not yet passed to the input handler
 *    is discarded;
 *  - after that the close handler is invoked.
 *
 * When called from the input handler, the input handler is not called
 * again for this channel. When called from another thread, an input handler
 * call running concurrently with this function may still happen;
 * no later calls are made.
 *
 * The close handler is invoked once per channel, whether the close was
 * initiated by this function or by the peer closing the connection.
 * Data sent after calling this function may or may not be delivered.
 *
 * Closing is terminal: a closed channel cannot be started again.
 * The function does not release the caller's reference; it is still
 * necessary to call zv_channel_release().
 *
 * Safe to call from any thread, including from the input handler.
 *
 * Returns 0 on success, or -1 if the channel is already being closed
 * (by an earlier call or because the peer closed the connection)
 * or if a memory allocation failed. If the channel is already being closed,
 * the input handler is still not called again.
 */
ZV_EXPORT int zv_channel_close(zv_channel_t * channel);

ZV_EXPORT zv_channel_t * zv_channel_retain(zv_channel_t * channel);
ZV_EXPORT void zv_channel_release(zv_channel_t * channel);

ZV_EXPORT zv_loop_t * zv_channel_get_loop(zv_channel_t * channel);

ZV_EXPORT void * zv_channel_set_extra_data(zv_channel_t * channel, void * extra_data);
ZV_EXPORT void * zv_channel_get_extra_data(zv_channel_t * channel);

ZV_EXPORT const struct sockaddr * zv_channel_get_local_addr(zv_channel_t * channel, socklen_t * addrlen);
ZV_EXPORT const char * zv_channel_get_local_addr_str(zv_channel_t * channel);

ZV_EXPORT const struct sockaddr * zv_channel_get_peer_addr(zv_channel_t * channel, socklen_t * addrlen);
ZV_EXPORT const char * zv_channel_get_peer_addr_str(zv_channel_t * channel);

ZV_EXPORT int zv_channel_send(zv_channel_t * channel, const void * data, size_t size);

ZV_EXPORT int zv_channel_send_sync(zv_channel_t* channel, const void* data, size_t size);

#if defined(ZV_CHANNEL_SEND_REF)
ZV_EXPORT int zv_channel_send_ref(
    zv_channel_t * channel,
    const void * data,
    size_t size,
    void (*after_send)(void*),
    void * thunk
);
#endif

enum zv_log_level;
ZV_EXPORT void zv_channel_set_log_level(enum zv_log_level level);

#if defined(__cplusplus)
}
#endif

#endif /* !defined(ZV_CHANNEL_H) */
