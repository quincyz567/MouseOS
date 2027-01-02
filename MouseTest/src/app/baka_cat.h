#pragma once
#include "app.h"
#include "app_context.h"

class BakaCat : public App {
  public:

    BakaCat(AppContext& context);
    
    void start() override;
    void run() override;
    void stop() override;

    void render(Display& display) override;

  private:

    uint8_t block_size_ = 5;
    
};
