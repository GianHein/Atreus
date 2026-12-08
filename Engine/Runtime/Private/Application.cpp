#include "Atreus/Runtime/Application.h"

static bool quit = false;

bool application_should_quit()
{
  return quit;
}

void application_request_quit()
{
  quit = true;
}