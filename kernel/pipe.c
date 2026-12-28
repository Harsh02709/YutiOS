#include <yuti/pipe.h>

int pipe_send(struct byte_pipe *pipe, uint64_t value, bool reader_closed) {
    if (reader_closed || value > UINT8_MAX) return PIPE_END;
    if (pipe->count == PIPE_BYTES) return PIPE_WAIT;
    pipe->data[(pipe->head + pipe->count) % PIPE_BYTES] = (uint8_t)value;
    ++pipe->count;
    return 1;
}

int pipe_receive(struct byte_pipe *pipe, bool writer_closed) {
    /* A closed producer can still have pending bytes in the FIFO. */
    if (!pipe->count) return writer_closed ? PIPE_END : PIPE_WAIT;
    uint8_t value = pipe->data[pipe->head];
    pipe->data[pipe->head] = 0;
    pipe->head = (pipe->head + 1) % PIPE_BYTES;
    --pipe->count;
    return value;
}
