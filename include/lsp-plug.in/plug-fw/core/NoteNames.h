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

#ifndef LSP_PLUG_IN_PLUG_FW_CORE_NOTENAMES_H_
#define LSP_PLUG_IN_PLUG_FW_CORE_NOTENAMES_H_

#include <lsp-plug.in/plug-fw/version.h>

#include <lsp-plug.in/common/status.h>
#include <lsp-plug.in/common/types.h>
#include <lsp-plug.in/lltl/parray.h>
#include <lsp-plug.in/runtime/LSPString.h>

namespace lsp
{
    namespace core
    {
        /**
         * List of names that plugin assigns to MIDI notes.
         * Not RT-safe.
         */
        class NoteNames
        {
            public:
                static constexpr size_t     CHANNELS        = 16;       // Number of MIDI channels
                static constexpr size_t     NOTES           = 128;      // Number of MIDI notes
                static constexpr uint32_t   ALL_CHANNELS    = 0xffff;   // Bit mask for all MIDI channels

            private:
                typedef struct item_t
                {
                    uint32_t            nChannels;      // Bit mask of MIDI channels
                    uint32_t            nNote;          // MIDI note number
                    LSPString           sName;          // Name of the note
                } item_t;

            private:
                lltl::parray<item_t>    vItems;

            public:
                explicit NoteNames();
                NoteNames(const NoteNames &) = delete;
                NoteNames(NoteNames &&) = delete;
                ~NoteNames();

                NoteNames & operator = (const NoteNames &) = delete;
                NoteNames & operator = (NoteNames &&) = delete;

            public:
                /**
                 * Add name for the note. Several names can be added for the same note.
                 *
                 * @param channels bit mask of MIDI channels, bit 0 matches the first channel
                 * @param note MIDI note number, notes out of MIDI range are silently ignored
                 * @param name name of the note, empty names are silently ignored
                 * @return status of operation
                 */
                status_t        add(uint32_t channels, uint32_t note, const LSPString *name);

                /**
                 * Get name of the note. If there are several different names for the note, they are
                 * joined in the order of addition: "Kick / Sub"
                 *
                 * @param dst string to store the name, will be empty if note has no name
                 * @param channel MIDI channel number starting with 0
                 * @param note MIDI note number
                 * @return status of operation
                 */
                status_t        get(LSPString *dst, size_t channel, uint32_t note) const;

                /**
                 * Remove all names
                 */
                void            clear();

                /**
                 * Check that there are no names
                 * @return true if there are no names
                 */
                inline bool     is_empty() const        { return vItems.is_empty();     }
        };

    } /* namespace core */
} /* namespace lsp */

#endif /* LSP_PLUG_IN_PLUG_FW_CORE_NOTENAMES_H_ */
