#ifndef KV_TIK_STREAM_H
#define KV_TIK_STREAM_H
#define KV_TIK_STREAM_OPCODE 0x0E
#define KV_TIK_STREAM_TOKEN "0E"
#define KV_TIK_STREAM_TOKEN_LOWER "0e"
#define KV_TIK_STREAM_NATIVE "tiks/stream.op"
#if !defined(KV_TIK_STREAM_OPCODE_ONLY)
#include <stdint.h>
typedef struct {
    int64_t fd;
    void *buffer;
    uint64_t capacity, chunk, ticks, bytes, completed, error;
} TikStream;
enum { TikDone, TikEof, TikInvalid, TikCapacity, TikError };
#endif
#endif
