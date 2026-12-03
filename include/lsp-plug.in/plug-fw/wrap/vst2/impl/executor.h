/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-plugins
 * Created on: 3 дек. 2026 г.
 *
 * lsp-plugins is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * any later version.
 *
 * lsp-plugins is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with lsp-plugins. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef LSP_PLUG_IN_PLUG_FW_WRAP_VST2_IMPL_EXECUTOR_H_
#define LSP_PLUG_IN_PLUG_FW_WRAP_VST2_IMPL_EXECUTOR_H_

#include <lsp-plug.in/plug-fw/version.h>

#include <lsp-plug.in/ipc/Thread.h>

#include <lsp-plug.in/plug-fw/wrap/vst2/executor.h>

namespace lsp
{
    namespace vst2
    {
        Executor::Executor(ipc::IExecutor *executor)
        {
            pExecutor       = executor;
            atomic_store(&nActiveTasks, 0);
            bOffline        = false;
        }

        Executor::~Executor()
        {
            pExecutor       = NULL;
        }

        void Executor::wait_for_active_tasks()
        {
            while (atomic_load(&nActiveTasks) > 0)
                ipc::Thread::sleep(10);
        }

        bool Executor::set_offline_mode(bool offline)
        {
            if (bOffline == offline)
                return offline;

            // We need to wait until all offline tasks have finished before switching to offline mode
            if (offline)
                wait_for_active_tasks();

            bOffline        = offline;
            return !offline;
        }

        void Executor::task_finished(ipc::ITask *task)
        {
            set_executor(task, NULL);
            atomic_add(&nActiveTasks, -1);
        }

        bool Executor::submit(ipc::ITask *task)
        {
            if (pExecutor == NULL)
                return false;

            // Immediately execute task in offline mode
            if (bOffline)
            {
                run_task(task);
                return true;
            }

            // Try to submit task
            atomic_add(&nActiveTasks, 1);
            set_executor(task, this);
            if (pExecutor->submit(task))
                return true;

            // Failed to submit task, release resources
            set_executor(task, NULL);
            atomic_add(&nActiveTasks, -1);

            return true;
        }

        void Executor::shutdown()
        {
            // We need to wait until all offline tasks have been executed
            wait_for_active_tasks();
        }

    } /* namespace vst2 */
} /* namespace lsp */



#endif /* LSP_PLUG_IN_PLUG_FW_WRAP_VST2_IMPL_EXECUTOR_H_ */
