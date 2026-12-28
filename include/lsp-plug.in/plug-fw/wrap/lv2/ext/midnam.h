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

#ifndef LSP_PLUG_IN_PLUG_FW_WRAP_LV2_EXT_MIDNAM_H_
#define LSP_PLUG_IN_PLUG_FW_WRAP_LV2_EXT_MIDNAM_H_

#include <lsp-plug.in/plug-fw/version.h>

#include <lv2/core/lv2.h>

// The definitions originally taken from Ardour (libs/ardour/ardour/lv2_extensions.h)
#define LV2_MIDNAM_URI                  "http://ardour.org/lv2/midnam"
#define LV2_MIDNAM_PREFIX               LV2_MIDNAM_URI "#"

#define LV2_MIDNAM__interface           LV2_MIDNAM_PREFIX "interface"       /* plugin extension data */
#define LV2_MIDNAM__update              LV2_MIDNAM_PREFIX "update"          /* host feature          */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef void *LV2_Midnam_Handle;

/**
 * Host feature, LV2_MIDNAM__update
 */
typedef struct LV2_Midnam
{
    /** Opaque host data */
    LV2_Midnam_Handle   handle;

    /** Request from run() that the host should re-read the MIDNAM document */
    void              (*update)(LV2_Midnam_Handle handle);
} LV2_Midnam;

/**
 * Plugin extension data, LV2_MIDNAM__interface
 */
typedef struct LV2_Midnam_Interface
{
    /** Get the null-terminated MIDNAM XML document or NULL. The model name should be unique for each plugin instance */
    char             *(*midnam)(LV2_Handle instance);

    /** Get the null-terminated unique model name used in the MIDNAM document or NULL */
    char             *(*model)(LV2_Handle instance);

    /** Free the string returned by midnam() or model(), the host may also pass NULL */
    void              (*free)(char *str);
} LV2_Midnam_Interface;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* LSP_PLUG_IN_PLUG_FW_WRAP_LV2_EXT_MIDNAM_H_ */
