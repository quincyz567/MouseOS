#pragma once
#include "app_context.h"

class App {
  public:
    virtual void start(AppContext& context) = 0;
    virtual void run(AppContext& context) = 0;
    virtual void stop(AppContext& context) {}
};