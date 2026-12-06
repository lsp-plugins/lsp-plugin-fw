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

#include <lsp-plug.in/plug-fw/version.h>

#include <lsp-plug.in/ipc/Thread.h>

#include <lsp-plug.in/plug-fw/core/Executor.h>

namespace lsp
{
    namespace core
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
            // Immediately execute task in offline mode
            if (bOffline)
            {
                run_task(task);
                return true;
            }

            if (pExecutor == NULL)
                return false;

            // Try to submit task
            atomic_add(&nActiveTasks, 1);
            set_executor(task, this);
            if (pExecutor->submit(task))
                return true;

            // Failed to submit task, release resources
            set_executor(task, NULL);
            atomic_add(&nActiveTasks, -1);

            return false;
        }

        void Executor::shutdown()
        {
            // We need to wait until all offline tasks have been executed
            wait_for_active_tasks();
        }

    } /* namespace core */
} /* namespace lsp */

