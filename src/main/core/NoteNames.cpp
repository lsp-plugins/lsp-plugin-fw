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
            for (size_t i=0; i<NUM_NOTES; ++i)
                vMapping[i]         = NULL;
            nSubmitted      = 0;
            nCapacity       = 0;
        }

        NoteNames::~NoteNames()
        {
            clear();
        }

        void NoteNames::clear()
        {
            // For each note cleanup it's mappings
            for (size_t i=0; i<NUM_NOTES; ++i)
            {
                // Check that the mapping of the note is not empty
                item_t *list    = vMapping[i];
                if (list == NULL)
                    continue;

                // Drop the contents of the linked list
                vMapping[i]     = NULL;
                do
                {
                    item_t *next    = list->pNext;
                    delete list;
                    list            = next;
                } while (list != NULL);
            }

            // Reset counters
            nSubmitted      = 0;
            nCapacity       = 0;
        }

        NoteNames::item_t **NoteNames::find_by_name(item_t **root, const LSPString *name)
        {
            for ( ; *root != NULL; root = &(*root)->pNext)
            {
                if ((*root)->sName.equals(name))
                    break;
            }
            return root;
        }

        status_t NoteNames::submit(uint32_t channels, uint32_t note, const LSPString *name)
        {
            if (name == NULL)
                return STATUS_BAD_ARGUMENTS;
            if (channels > ALL_CHANNELS_MASK)
                return STATUS_INVALID_VALUE;
            if (note >= NUM_NOTES)
                return STATUS_INVALID_VALUE;

            // Do not perform mapping for empty channel or note name
            if ((channels == 0) || (name->is_empty()))
                return STATUS_OK;

            // First, find the mapping with the same name and update channel flags
            item_t **dst    = find_by_name(&vMapping[note], name);
            item_t *item    = *dst;

            if (item != NULL)
            {
                // Increment number of submitted items only if the mask has changed
                const uint32_t mask = item->nChannels;
                if ((mask & channels) != channels)
                {
                    item->nChannels     = mask | channels;
                    ++nSubmitted;
                }
                return STATUS_OK;
            }

            // Create new mapping item and add it to the collection
            item    = new item_t();
            if (item == NULL)
                return STATUS_NO_MEM;

            if (!item->sName.set(name))
            {
                delete item;
                return STATUS_NO_MEM;
            }

            item->pNext     = NULL;
            item->nChannels = channels;

            // Put the item to the collection
            *dst            = item;
            ++nSubmitted;
            ++nCapacity;

            return STATUS_OK;
        }

        status_t NoteNames::get(LSPString *dst, size_t channel, uint32_t note) const
        {
            if (dst == NULL)
                return STATUS_BAD_ARGUMENTS;
            if ((channel >= NUM_CHANNELS) || (note >= NUM_NOTES))
                return STATUS_INVALID_VALUE;

            LSPString result;
            const uint32_t mask = 1 << channel;

            for (item_t *item = vMapping[note]; item != NULL; item = item->pNext)
            {
                // Skip mappings not related to this MIDI channel
                if (!(item->nChannels & mask))
                    continue;

                // Separate multiple note names with the '/' character
                if ((!result.is_empty()) && (!result.append_ascii(" / ")))
                    return STATUS_NO_MEM;

                // Append note name to the result
                if (!result.append(&item->sName))
                    return STATUS_NO_MEM;
            }

            dst->swap(&result);
            return STATUS_OK;
        }

    } /* namespace core */
} /* namespace lsp */
