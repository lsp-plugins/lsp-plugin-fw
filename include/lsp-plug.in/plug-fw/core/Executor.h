/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-plugin-fw
 * Created on: 3 дек. 2026 г.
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

#ifndef LSP_PLUG_IN_PLUG_FW_CORE_EXECUTOR_H_
#define LSP_PLUG_IN_PLUG_FW_CORE_EXECUTOR_H_

#include <lsp-plug.in/plug-fw/version.h>

#include <lsp-plug.in/common/atomic.h>
#include <lsp-plug.in/ipc/IExecutor.h>

namespace lsp
{
    namespace core
    {
        /**
         * Executor service used for running offline tasks.
         * Works as a client to factory's executor.
         * Allows to switch between online (realtime) and offline modes.
         * Executes tasks immediately for offline mode.
         */
        class Executor: public ipc::IExecutor
        {
            private:
                ipc::IExecutor             *pExecutor;
                atomic_t                    nActiveTasks;
                bool                        bOffline;

            private:
                void                        wait_for_active_tasks();

            public:
                Executor(ipc::IExecutor *executor);
                Executor(const Executor &) = delete;
                Executor(Executor &&) = delete;
                ~Executor();

                Executor & operator = (const Executor &) = delete;
                Executor & operator = (Executor &&) = delete;

            public:
                /**
                 * Set offline mode for the executor
                 * @param offline offline mode
                 * @return previous state of the offline mode
                 */
                bool                        set_offline_mode(bool offline);
                inline bool                 is_offline_mode(bool offline) const     { return bOffline; }

            protected:
                virtual void                task_finished(ipc::ITask *task) override;

            public:
                virtual bool                submit(ipc::ITask *task) override;
                virtual void                shutdown() override;
        };

    } /* namespace core */
} /* namespace lsp */



#endif /* LSP_PLUG_IN_PLUG_FW_CORE_EXECUTOR_H_ */
