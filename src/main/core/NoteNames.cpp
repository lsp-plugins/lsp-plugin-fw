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

namespace lsp
{
    namespace core
    {
        NoteNames::NoteNames()
        {
        }

        NoteNames::~NoteNames()
        {
            clear();
        }

        void NoteNames::clear()
        {
            for (size_t i=0, n=vItems.size(); i<n; ++i)
                delete vItems.uget(i);
            vItems.flush();
        }

        status_t NoteNames::add(uint32_t channels, uint32_t note, const LSPString *name)
        {
            if (name == NULL)
                return STATUS_BAD_ARGUMENTS;

            channels       &= ALL_CHANNELS;
            if ((channels == 0) || (note >= NOTES) || (name->is_empty()))
                return STATUS_OK;

            item_t *item    = new item_t;
            if (item == NULL)
                return STATUS_NO_MEM;

            item->nChannels = channels;
            item->nNote     = note;
            if ((!item->sName.set(name)) || (!vItems.add(item)))
            {
                delete item;
                return STATUS_NO_MEM;
            }

            return STATUS_OK;
        }

        status_t NoteNames::get(LSPString *dst, size_t channel, uint32_t note) const
        {
            if ((dst == NULL) || (channel >= CHANNELS))
                return STATUS_BAD_ARGUMENTS;

            LSPString result;
            const uint32_t mask = 1 << channel;

            for (size_t i=0, n=vItems.size(); i<n; ++i)
            {
                const item_t *item  = vItems.uget(i);
                if ((item->nNote != note) || (!(item->nChannels & mask)))
                    continue;

                // Do not repeat the same name
                bool found          = false;
                for (size_t j=0; (j<i) && (!found); ++j)
                {
                    const item_t *prev  = vItems.uget(j);
                    found               = (prev->nNote == note) && (prev->nChannels & mask) && (prev->sName.equals(&item->sName));
                }
                if (found)
                    continue;

                if ((!result.is_empty()) && (!result.append_ascii(" / ")))
                    return STATUS_NO_MEM;
                if (!result.append(&item->sName))
                    return STATUS_NO_MEM;
            }

            dst->swap(&result);
            return STATUS_OK;
        }

    } /* namespace core */
} /* namespace lsp */
