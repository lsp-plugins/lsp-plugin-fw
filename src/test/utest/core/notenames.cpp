/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *
 * This file is part of lsp-plugin-fw
 * Created on: 29 Dec 2026
 *
 * lsp-plugin-fw is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * any later version.
 *
 * lsp-plugin-fw is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with lsp-plugin-fw. If not, see <https://www.gnu.org/licenses/>.
 */

#include <lsp-plug.in/plug-fw/core/NoteNames.h>
#include <lsp-plug.in/test-fw/utest.h>

UTEST_BEGIN("plug_fw.core", notenames)

    void submit(core::NoteNames & names, uint32_t channels, uint32_t note, const char *name)
    {
        LSPString tmp;
        UTEST_ASSERT(tmp.set_utf8(name));
        UTEST_ASSERT(names.submit(channels, note, &tmp) == STATUS_OK);
    }

    void check(const core::NoteNames & names, size_t channel, uint32_t note, const char *expected)
    {
        LSPString tmp;
        UTEST_ASSERT(tmp.set_ascii("garbage"));
        UTEST_ASSERT(names.get(&tmp, channel, note) == STATUS_OK);
        UTEST_ASSERT_MSG(tmp.equals_utf8(expected),
            "channel=%d, note=%d: got '%s', expected '%s'", int(channel), int(note), tmp.get_utf8(), expected);
    }

    UTEST_MAIN
    {
        core::NoteNames names;
        LSPString tmp;

        UTEST_ASSERT(names.is_empty());
        check(names, 0, 36, "");

        // Invalid arguments
        UTEST_ASSERT(names.submit(1 << 16, 36, &tmp) == STATUS_INVALID_VALUE); // Bad channel
        UTEST_ASSERT(names.submit(core::NoteNames::ALL_CHANNELS_MASK, 128, &tmp) == STATUS_INVALID_VALUE); // Bad note
        UTEST_ASSERT(names.submit(1, 36, NULL) == STATUS_BAD_ARGUMENTS); // Bad note name

        UTEST_ASSERT(names.get(NULL, 0, 36) == STATUS_BAD_ARGUMENTS);   // Bad note name destination pointer
        UTEST_ASSERT(names.get(&tmp, 16, 36) == STATUS_INVALID_VALUE);  // Bad channel number
        UTEST_ASSERT(names.get(&tmp, 0, 128) == STATUS_INVALID_VALUE);  // Bad note number

        // Items that should be ignored
        submit(names, 0, 36, "No channel");                             // Empty channel
        submit(names, core::NoteNames::ALL_CHANNELS_MASK, 36, "");      // Empty note name
        UTEST_ASSERT(names.is_empty());
        UTEST_ASSERT(names.submitted() == 0);
        UTEST_ASSERT(names.capacity() == 0);

        // Join, channel filtering and duplicates
        submit(names, core::NoteNames::ALL_CHANNELS_MASK, 36, "Kick");
        UTEST_ASSERT(names.submitted() == 1);
        UTEST_ASSERT(names.capacity() == 1);

        submit(names, 1 << 9, 36, "Sub");
        UTEST_ASSERT(names.submitted() == 2);
        UTEST_ASSERT(names.capacity() == 2);

        submit(names, core::NoteNames::ALL_CHANNELS_MASK, 36, "Kick");
        UTEST_ASSERT(names.submitted() == 2);
        UTEST_ASSERT(names.capacity() == 2);

        submit(names, 1 << 0, 0, "First");
        UTEST_ASSERT(names.submitted() == 3);
        UTEST_ASSERT(names.capacity() == 3);

        submit(names, 1 << 5, 0, "First");
        UTEST_ASSERT(names.submitted() == 4);
        UTEST_ASSERT(names.capacity() == 3);

        submit(names, 1 << 15, 127, "Малый барабан");
        UTEST_ASSERT(names.submitted() == 5);
        UTEST_ASSERT(names.capacity() == 4);

        check(names, 0, 36, "Kick");
        check(names, 9, 36, "Kick / Sub");
        check(names, 15, 36, "Kick");
        check(names, 0, 0, "First");
        check(names, 1, 0, "");
        check(names, 15, 127, "Малый барабан");
        check(names, 14, 127, "");

        names.clear();
        UTEST_ASSERT(names.is_empty());
        check(names, 9, 36, "");
    }

UTEST_END
