#pragma once
#include <vector>
#include "app.h"
#include "app_context.h"



class AppManager {
    public:
        AppManager(AppContext& app_context);

        void screenshot();

        void run(AppContext& app_context);

        void startApp(App& app, AppContext& app_context);

    private:
        std::vector<App*> active_apps_;

        AppContext& app_context_;
};