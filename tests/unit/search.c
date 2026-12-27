#include "filesystem/snapshot.h"
#include <yuti/xpm.h>

#include <assert.h>
#include <stdio.h>
#include <string.h>

static struct fs_match hits[FS_MAX_ENTRIES];

static size_t search(const char *query)
{
    return fs_search(query, hits, FS_MAX_ENTRIES);
}

static void phrases(void)
{
    fs_init();
    assert(fs_mkdir("Night Sky") == FS_OK);
    assert(fs_write("Night Sky/a", "starlight") == FS_OK);
    assert(fs_write("b", "under a night sky, quiet night sky!") == FS_OK);
    assert(fs_write("night sky.txt", "daylight") == FS_OK);
    assert(fs_write("c", "night  sky or night-sky") == FS_OK);
    assert(search("night sky") == 4);
    assert(search("\"NiGhT sKy\"") == 3);
    assert(!strcmp(hits[0].file->name, "night sky.txt"));
    assert(!strcmp(hits[1].file->name, "b"));
    assert(!strcmp(hits[2].file->name, "a"));
    assert(hits[0].score > hits[1].score && hits[1].score > hits[2].score);
    assert(!hits[0].length && hits[0].offset == hits[0].file->size);
    assert(hits[1].length == 9 && hits[1].offset == 8);
    assert(fs_search("\"night sky\"", hits, 1) == 1 && hits[0].score == 7);
    assert(search("QUI \"night sky\"") == 1 && hits[0].offset == 8);
    assert(search("\"night sky\" und") == 1 && hits[0].offset == 0 && hits[0].length == 3);
    assert(search("ni \"night sky\" qui") == 1 && hits[0].length == 9);
    assert(search("\"night sky\" \"sky!\"") == 1);
    assert(search("\"ight sk\"") == 3); /* Partial words in a literal substring. */
    assert(search("\"ight\" in:home") == 4);
    assert(search("\"night  sky\"") == 1 && hits[0].length == 10);
    assert(search("\"Night sky/a\"") == 1 && !hits[0].length);
    assert(search("\"night sky\" sta") == 1 && hits[0].length == 3);
    assert(search("\"-sky\"") == 1 && hits[0].offset == 19);
    assert(search("\"!\"") == 1 && hits[0].length == 1);
    assert(fs_write("d", "#ABCDefgh123?!\n##abcDEFgh456") == FS_OK);
    assert(search("\"#abcdefgh456\"") == 1 && hits[0].offset == 16);
    assert(!search("\"#abcdefgh789\""));
    assert(search("\"?!\n##\"") == 1 && hits[0].length == 5);
    assert(!search("\"?! ##\""));
    assert(!search("abcdefgh789"));
    assert(search("abcdefghi") == 0);
}

static void filters(void)
{
    fs_init();
    assert(search("in:home") == 0);
    size_t guides = search("IN:DOCS");
    assert(guides > 1);
    for (size_t i = 0; i < guides; ++i)
        assert(!strncmp(hits[i].file->path, "/docs/", 6) && !hits[i].length);
    assert(fs_mkdir("folder") == FS_OK);
    assert(fs_copy("/docs/interrupts.txt", "folder/test") == FS_OK);
    assert(fs_write("/temp/t", "Keyboard interrupts") == FS_OK);
    assert(fs_write("local", "in:docs") == FS_OK);
    assert(fs_touch("empty") == FS_OK);
    assert(fs_mkdir("/docs2") == FS_OK && fs_touch("/docs2/free") == FS_OK);
    assert(search("in:home") == 3 && search("in:docs") == guides);
    assert(search("in:HOME  \"keyboard interrupts\"\tIN:home") == 1);
    assert(!strcmp(hits[0].file->name, "test"));
    assert(search("keyb in:docs inter") == 1);
    assert(!strcmp(hits[0].file->path, "/docs/interrupts.txt"));
    assert(search("\"in:docs\" in:home") == 1);
    assert(!strcmp(hits[0].file->name, "local"));

    assert(fs_move("folder", "/temp/outside") == FS_OK);
    assert(!search("\"keyboard interrupts\" in:home"));
    assert(fs_move("/temp/outside", "blue moon") == FS_OK);
    assert(search("\"blue moon/test\" keyb in:home") == 1);
    static uint8_t saved[SNAPSHOT_MAX];
    size_t len = snapshot_encode(saved);
    fs_init();
    assert(!search("\"blue moon/test\""));
    assert(snapshot_restore(saved, len));
    assert(search("\"blue moon/test\" \"keyboard interrupts\" in:home") == 1);
    assert(fs_write("blue moon/test", "snow") == FS_OK);
    assert(!search("\"keyboard interrupts\" in:home"));
    assert(fs_remove("blue moon/test") == FS_OK);
    assert(!search("\"blue moon/test\""));
}

static void file_types(void)
{
    fs_init();
    struct xpm_image art = {0};
    char data[FS_TEXT_MAX + 1];
    art.pixels[0] = XPM_COLORS;
    assert(!xpm_encode(&art, data));
    art.pixels[0] = XPM_COLORS - 1;
    assert(xpm_encode(&art, data));
    assert(fs_write("ridge.txt", data) == FS_OK);
    assert(fs_write("note.xpm", "type:paint") == FS_OK);
    assert(fs_touch("empty") == FS_OK);
    assert(search("in:home type:text") == 2);
    assert(search("TyPe:PAINT") == 1 && hits[0].file->drawing);
    assert(!hits[0].length && hits[0].offset == strlen(data));
    assert(search("in:home ridge type:paint type:paint \"XPM2\"") == 1);
    assert(search("in:home \"type:paint\" type:text") == 1);
    assert(!strcmp(hits[0].file->name, "note.xpm"));
    assert(!search("in:docs type:paint"));
    assert(!search("type:text type:paint"));
    assert(!search("type:paint type:text"));
    assert(!search("type:") && !search("type:paints") && !search("type:txt"));

    assert(fs_copy("ridge.txt", "copy") == FS_OK);
    assert(fs_search("type:paint", hits, 1) == 1 && search("type:paint") == 2);
    assert(fs_append("copy", "x") == FS_OK && search("type:paint") == 1);
    data[strlen(data)-2] = '?';
    assert(fs_write("ridge.txt", data) == FS_OK && !search("type:paint"));
    assert(search("in:home type:text") == 4);
    assert(fs_remove("ridge.txt") == FS_OK);
    assert(xpm_encode(&art, data));
    assert(fs_write("new", data) == FS_OK);
    assert(fs_move("new", "photo") == FS_OK && search("type:paint photo") == 1);
    static uint8_t saved[SNAPSHOT_MAX];
    size_t len = snapshot_encode(saved);
    fs_init();
    assert(!search("type:paint"));
    assert(snapshot_restore(saved, len));
    assert(search("type:paint photo") == 1 && search("in:home type:text") == 3);
    assert(fs_remove("photo") == FS_OK && fs_touch("photo") == FS_OK);
    assert(!search("type:paint"));
}

static void boundaries(void)
{
    fs_init();
    assert(fs_write("tag", "tag") == FS_OK);
    const char *bad[] = {
        NULL, "", "  ", "!!!", "\"", "\"\"", "tag \"open", "tag \"\"",
        "in:", "in:unknown", "in:docs2", "in:docs in:home", "in:home \""
    };
    for (size_t i = 0; i < sizeof bad / sizeof *bad; ++i)
        assert(search(bad[i]) == 0);
    assert(!fs_search("in:home", hits, 0) && !fs_search("tag", NULL, 1));

    static char query[FS_TEXT_MAX + 4];
    memset(query, 'a', sizeof query);
    query[0] = '"';
    query[FS_TEXT_MAX + 1] = 0;
    assert(fs_write("long", query + 1) == FS_OK);
    query[FS_TEXT_MAX + 1] = '"';
    query[FS_TEXT_MAX + 2] = 0;
    assert(search(query) == 1 && hits[0].length == FS_TEXT_MAX && !hits[0].offset);
    query[FS_TEXT_MAX + 1] = 'a';
    query[FS_TEXT_MAX + 2] = '"';
    query[FS_TEXT_MAX + 3] = 0;
    assert(!search(query));
}

int main(void)
{
    phrases();
    filters();
    file_types();
    boundaries();
    puts("PASS exact phrases, ranking, location and content type filters, reindexing and limits");
}
