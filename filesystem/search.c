#include "index.h"

#include <stdint.h>
#include <string.h>

/* An inverted index with a fixed memory budget. Each bucket records a set of
 * documents containing a given word prefix. Longer words share an eight-byte
 * key; every candidate is verified so collisions never become results. */
#define BUCKETS 8192
#define PREFIX_LIMIT 8
_Static_assert(FS_MAX_ENTRIES <= 64, "posting bits must fit in a uint64_t");
static uint64_t postings[BUCKETS];
static const struct fs_entry *documents[FS_MAX_ENTRIES];

struct word {
    const char *start;
    size_t length;
};

static unsigned char fold(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ? c : 0;
}

static bool next_word(const char **cursor, struct word *word)
{
    const char *p = *cursor;
    while (*p && !fold(*p))
        ++p;
    word->start = p;
    while (fold(*p))
        ++p;
    word->length = (size_t)(p - word->start);
    *cursor = p;
    return word->length != 0;
}

static size_t bucket(size_t hash, char c)
{
    return (hash * 33 + fold(c)) % BUCKETS;
}

static void update_field(const char *field, uint64_t bit, bool insert)
{
    struct word w;
    while (next_word(&field, &w)) {
        size_t hash = 0;
        for (size_t i = 0; i < w.length && i < PREFIX_LIMIT; ++i) {
            hash = bucket(hash, w.start[i]);
            if (insert)
                postings[hash] |= bit;
            else
                postings[hash] &= ~bit;
        }
    }
}

void index_reset(void)
{
    memset(postings, 0, sizeof postings);
    memset(documents, 0, sizeof documents);
}

void index_insert(size_t id, const struct fs_entry *entry)
{
    if (entry->directory)
        return;
    documents[id] = entry;
    update_field(entry->path, UINT64_C(1) << id, true);
    update_field(entry->text, UINT64_C(1) << id, true);
}

void index_remove(size_t id)
{
    if (documents[id]) {
        update_field(documents[id]->path, UINT64_C(1) << id, false);
        update_field(documents[id]->text, UINT64_C(1) << id, false);
        documents[id] = NULL;
    }
}

static bool has_prefix(struct word word, struct word prefix)
{
    if (word.length < prefix.length)
        return false;
    for (size_t i = 0; i < prefix.length; ++i)
        if (fold(word.start[i]) != fold(prefix.start[i]))
            return false;
    return true;
}

/* Prefer exact matches to prefixes, filename to body, body to parent path. */
static struct fs_match rank_file(const struct fs_entry *file, const char *query)
{
    struct fs_match hit = {.file = file, .offset = file->size};
    struct word term, word;
    while (next_word(&query, &term)) {
        size_t best = 0;
        const char *path = file->path;
        while (next_word(&path, &word)) {
            if (has_prefix(word, term)) {
                size_t points = (word.start >= file->name ? 6 : 1)
                                + (word.length == term.length);
                if (points > best)
                    best = points;
            }
        }
        const char *body = file->text;
        while (next_word(&body, &word)) {
            if (!has_prefix(word, term))
                continue;
            size_t points = 3 + (word.length == term.length);
            if (points > best)
                best = points;
            size_t offset = (size_t)(word.start - file->text);
            if (offset < hit.offset) {
                hit.offset = offset;
                hit.length = term.length;
            }
        }
        if (!best)
            return (struct fs_match){0};
        hit.score += best;
    }
    return hit;
}

size_t fs_search(const char *query, struct fs_match *matches, size_t capacity)
{
    if (!query || !matches || !capacity)
        return 0;
    struct word term;
    const char *cursor = query;
    uint64_t candidates = UINT64_MAX;
    while (next_word(&cursor, &term)) {
        size_t hash = 0;
        for (size_t i = 0; i < term.length && i < PREFIX_LIMIT; ++i)
            hash = bucket(hash, term.start[i]);
        candidates &= postings[hash];
        if (!candidates)
            return 0;
    }

    size_t count = 0;
    for (size_t id = 0; id < FS_MAX_ENTRIES; ++id) {
        if (!(candidates & (UINT64_C(1) << id)) || !documents[id])
            continue;
        struct fs_match hit = rank_file(documents[id], query);
        if (!hit.score)
            continue;
        size_t pos = count;
        while (pos && matches[pos - 1].score < hit.score) {
            if (pos < capacity)
                matches[pos] = matches[pos - 1];
            --pos;
        }
        if (pos < capacity) {
            matches[pos] = hit;
            if (count < capacity)
                ++count;
        }
    }
    return count;
}
