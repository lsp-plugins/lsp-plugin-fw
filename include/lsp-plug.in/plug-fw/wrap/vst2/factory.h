/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-plugin-fw
 * Created on: 7 сент. 2024 г.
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

#ifndef LSP_PLUG_IN_PLUG_FW_WRAP_VST2_FACTORY_H_
#define LSP_PLUG_IN_PLUG_FW_WRAP_VST2_FACTORY_H_

#include <lsp-plug.in/plug-fw/version.h>

#include <lsp-plug.in/plug-fw/core/CatalogManager.h>
#include <lsp-plug.in/plug-fw/core/ICatalogFactory.h>
#include <lsp-plug.in/plug-fw/meta/types.h>
#include <lsp-plug.in/plug-fw/plug.h>
#include <lsp-plug.in/plug-fw/wrap/vst2/pluglist.h>
#include <lsp-plug.in/resource/ILoader.h>

namespace lsp
{
    namespace vst2
    {

        class Factory: public core::ICatalogFactory
        {
            private:
                uatomic_t               nReferences;        // Number of references
                uatomic_t               nRefExecutor;       // Number of references to the executor
                ipc::IExecutor         *pExecutor;          // Offline task executor
                ipc::Mutex              sMutex;             // Mutex for managing factory state
                resource::ILoader      *pLoader;            // Resource loader
                meta::package_t        *pPackage;           // Package information
                core::CatalogManager    sCatalogManager;    // Catalog management

            public:
                Factory();
                Factory(const Factory &) = delete;
                Factory(Factory &&) = delete;
                virtual ~Factory() override;

                Factory & operator = (const Factory &) = delete;
                Factory & operator = (Factory &&) = delete;

            public:
                size_t                  acquire();
                size_t                  release();
                PlugList               *make_plugin_list();

            public: // core::ICatalogFactory
                virtual core::Catalog  *acquire_catalog() override;
                virtual void            release_catalog(core::Catalog *catalog) override;

            public:
                const meta::package_t  *manifest() const;
                resource::ILoader      *resources();
                ipc::IExecutor         *acquire_executor();
                void                    release_executor();

                status_t                create_plugin(plug::Module **module, const char *vst2_uid);
        };

    } /* namespace vst2 */
} /* namespace lsp */


#endif /* LSP_PLUG_IN_PLUG_FW_WRAP_VST2_FACTORY_H_ */
