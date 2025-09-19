#include "../include/window_manager.hpp"
#include <glog/logging.h>

using ::std::unique_ptr;

bool WindowManager::wm_detected_ = false;

unique_ptr<WindowManager> WindowManager::Create() {
  // 1. Open X display.
  Display* display = XOpenDisplay(nullptr);
  if (display == nullptr) {
    LOG(ERROR) << "Failed to open X display " << XDisplayName(nullptr);
    return nullptr;
  }
  // 2. Construct WindowManager instance.
  return unique_ptr<WindowManager>(new WindowManager(display));
}

WindowManager::WindowManager(Display* display)
    : display_(CHECK_NOTNULL(display)),
      root_(DefaultRootWindow(display_)) {
}

WindowManager::~WindowManager() {
  XCloseDisplay(display_);
}

void WindowManager::Run()
{
  wm_detected_ = false;
  XSetErrorHandler(&WindowManager::OnWMDetected);
  XSelectInput(
      display_,
      root_,
      SubstructureRedirectMask | SubstructureNotifyMask);
  
  XSync(display_, false);
  if (wm_detected_) {
    LOG(ERROR) << "Detected another window manager on display "
              << XDisplayString(display_);
    return;
  }

  XSetErrorHandler(&WindowManager::OnXError);

    for (;;) {
    // 1. Get next event.
    XEvent e;
    XNextEvent(display_, &e);
    LOG(INFO) << "Received event: ";

    // 2. Dispatch event.
    switch (e.type) {
      // case CreateNotify:
      //   OnCreateNotify(e.xcreatewindow);
      //   break;
      // case DestroyNotify:
      //   OnDestroyNotify(e.xdestroywindow);
      //   break;
      // case ReparentNotify:
      //   OnReparentNotify(e.xreparent);
      //   break;
      // ...
      // // etc. etc.
      // ...
      default:
        LOG(WARNING) << "Ignored event";
    }
  }
}


int WindowManager::OnWMDetected(Display* display, XErrorEvent* e) {
  // In the case of an already running window manager, the error code from
  // XSelectInput is BadAccess. We don't expect this handler to receive any
  // other errors.
  CHECK_EQ(static_cast<int>(e->error_code), BadAccess);
  // Set flag.
  wm_detected_ = true;
  // The return value is ignored.
  return 0;
}

int WindowManager::OnXError(Display* display, XErrorEvent* e) { /* print e */ return 0; }
