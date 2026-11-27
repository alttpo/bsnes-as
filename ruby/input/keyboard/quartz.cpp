#pragma once

#include <IOKit/hid/IOHIDLib.h>

//reads keyboards through IOKit HID instead of CGEventSourceKeyState, which reports every key as released on newer
//macOS versions even with Input Monitoring granted; values arrive on a dispatch queue into `down`, indexed by usage
struct InputKeyboardQuartz {
  Input& input;
  InputKeyboardQuartz(Input& input) : input(input) {}

  shared_pointer<HID::Keyboard> hid{new HID::Keyboard};

  struct Key {
    string name;
    uint usage;
    uint usage2;  //right-hand modifier, or 0
  };
  vector<Key> keys;

  IOHIDManagerRef manager = nullptr;
  //one counter per device-independent usage; several keyboards may press the same usage
  volatile uint8_t down[256] = {};

  static auto valueCallback(void* context, IOReturn, void*, IOHIDValueRef value) -> void {
    auto self = (InputKeyboardQuartz*)context;
    IOHIDElementRef element = IOHIDValueGetElement(value);
    uint32_t page = IOHIDElementGetUsagePage(element);
    if(page != kHIDPage_KeyboardOrKeypad) return;
    uint32_t usage = IOHIDElementGetUsage(element);
    if(usage >= 256) return;
    self->down[usage] = IOHIDValueGetIntegerValue(value) != 0;
  }

  auto assign(uint inputID, bool value) -> void {
    auto& group = hid->buttons();
    if(group.input(inputID).value() == value) return;
    input.doChange(hid, HID::Keyboard::GroupID::Button, inputID, group.input(inputID).value(), value);
    group.input(inputID).setValue(value);
  }

  auto poll(vector<shared_pointer<HID::Device>>& devices) -> void {
    uint inputID = 0;
    for(auto& key : keys) {
      bool value = down[key.usage & 255] || (key.usage2 && down[key.usage2 & 255]);
      assign(inputID++, value);
    }
    devices.append(hid);
  }

  auto initialize() -> bool {
    keys.append({"Escape", 0x29, 0});
    keys.append({"F1", 0x3A, 0});
    keys.append({"F2", 0x3B, 0});
    keys.append({"F3", 0x3C, 0});
    keys.append({"F4", 0x3D, 0});
    keys.append({"F5", 0x3E, 0});
    keys.append({"F6", 0x3F, 0});
    keys.append({"F7", 0x40, 0});
    keys.append({"F8", 0x41, 0});
    keys.append({"F9", 0x42, 0});
    keys.append({"F10", 0x43, 0});
    keys.append({"F11", 0x44, 0});
    keys.append({"F12", 0x45, 0});
    keys.append({"F13", 0x68, 0});
    keys.append({"F14", 0x69, 0});
    keys.append({"F15", 0x6A, 0});
    keys.append({"F16", 0x6B, 0});
    keys.append({"F17", 0x6C, 0});
    keys.append({"F18", 0x6D, 0});
    keys.append({"F19", 0x6E, 0});
    keys.append({"F20", 0x6F, 0});

    keys.append({"Tilde", 0x35, 0});
    keys.append({"Num1", 0x1E, 0});
    keys.append({"Num2", 0x1F, 0});
    keys.append({"Num3", 0x20, 0});
    keys.append({"Num4", 0x21, 0});
    keys.append({"Num5", 0x22, 0});
    keys.append({"Num6", 0x23, 0});
    keys.append({"Num7", 0x24, 0});
    keys.append({"Num8", 0x25, 0});
    keys.append({"Num9", 0x26, 0});
    keys.append({"Num0", 0x27, 0});

    keys.append({"Dash", 0x2D, 0});
    keys.append({"Equal", 0x2E, 0});
    keys.append({"Delete", 0x2A, 0});

    keys.append({"Erase", 0x4C, 0});
    keys.append({"Home", 0x4A, 0});
    keys.append({"End", 0x4D, 0});
    keys.append({"PageUp", 0x4B, 0});
    keys.append({"PageDown", 0x4E, 0});

    keys.append({"A", 0x04, 0});
    keys.append({"B", 0x05, 0});
    keys.append({"C", 0x06, 0});
    keys.append({"D", 0x07, 0});
    keys.append({"E", 0x08, 0});
    keys.append({"F", 0x09, 0});
    keys.append({"G", 0x0A, 0});
    keys.append({"H", 0x0B, 0});
    keys.append({"I", 0x0C, 0});
    keys.append({"J", 0x0D, 0});
    keys.append({"K", 0x0E, 0});
    keys.append({"L", 0x0F, 0});
    keys.append({"M", 0x10, 0});
    keys.append({"N", 0x11, 0});
    keys.append({"O", 0x12, 0});
    keys.append({"P", 0x13, 0});
    keys.append({"Q", 0x14, 0});
    keys.append({"R", 0x15, 0});
    keys.append({"S", 0x16, 0});
    keys.append({"T", 0x17, 0});
    keys.append({"U", 0x18, 0});
    keys.append({"V", 0x19, 0});
    keys.append({"W", 0x1A, 0});
    keys.append({"X", 0x1B, 0});
    keys.append({"Y", 0x1C, 0});
    keys.append({"Z", 0x1D, 0});

    keys.append({"LeftBracket", 0x2F, 0});
    keys.append({"RightBracket", 0x30, 0});
    keys.append({"Backslash", 0x31, 0});
    keys.append({"Semicolon", 0x33, 0});
    keys.append({"Apostrophe", 0x34, 0});
    keys.append({"Comma", 0x36, 0});
    keys.append({"Period", 0x37, 0});
    keys.append({"Slash", 0x38, 0});

    keys.append({"Keypad1", 0x59, 0});
    keys.append({"Keypad2", 0x5A, 0});
    keys.append({"Keypad3", 0x5B, 0});
    keys.append({"Keypad4", 0x5C, 0});
    keys.append({"Keypad5", 0x5D, 0});
    keys.append({"Keypad6", 0x5E, 0});
    keys.append({"Keypad7", 0x5F, 0});
    keys.append({"Keypad8", 0x60, 0});
    keys.append({"Keypad9", 0x61, 0});
    keys.append({"Keypad0", 0x62, 0});

    keys.append({"Clear", 0x53, 0});
    keys.append({"Equals", 0x67, 0});
    keys.append({"Divide", 0x54, 0});
    keys.append({"Multiply", 0x55, 0});
    keys.append({"Subtract", 0x56, 0});
    keys.append({"Add", 0x57, 0});
    keys.append({"Enter", 0x58, 0});
    keys.append({"Decimal", 0x63, 0});

    keys.append({"Up", 0x52, 0});
    keys.append({"Down", 0x51, 0});
    keys.append({"Left", 0x50, 0});
    keys.append({"Right", 0x4F, 0});

    keys.append({"Tab", 0x2B, 0});
    keys.append({"Return", 0x28, 0});
    keys.append({"Spacebar", 0x2C, 0});
    keys.append({"Shift", 0xE1, 0xE5});
    keys.append({"Control", 0xE0, 0xE4});
    keys.append({"Option", 0xE2, 0xE6});
    keys.append({"Command", 0xE3, 0xE7});

    hid->setVendorID(HID::Keyboard::GenericVendorID);
    hid->setProductID(HID::Keyboard::GenericProductID);
    hid->setPathID(0);
    for(auto& key : keys) {
      hid->buttons().append(key.name);
    }

    //asks for Input Monitoring permission if the app lacks it
    if(!CGPreflightListenEventAccess()) CGRequestListenEventAccess();

    manager = IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);
    if(!manager) return false;
    CFMutableDictionaryRef match = CFDictionaryCreateMutable(kCFAllocatorDefault, 0,
      &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    int page = kHIDPage_GenericDesktop, usage = kHIDUsage_GD_Keyboard;
    CFNumberRef pageRef = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &page);
    CFNumberRef usageRef = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &usage);
    CFDictionarySetValue(match, CFSTR(kIOHIDDeviceUsagePageKey), pageRef);
    CFDictionarySetValue(match, CFSTR(kIOHIDDeviceUsageKey), usageRef);
    IOHIDManagerSetDeviceMatching(manager, match);
    CFRelease(pageRef);
    CFRelease(usageRef);
    CFRelease(match);
    IOHIDManagerRegisterInputValueCallback(manager, &valueCallback, this);
    IOHIDManagerSetDispatchQueue(manager, dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0));
    IOHIDManagerOpen(manager, kIOHIDOptionsTypeNone);
    IOHIDManagerActivate(manager);

    return true;
  }

  auto terminate() -> void {
    if(manager) {
      IOHIDManagerCancel(manager);
      IOHIDManagerClose(manager, kIOHIDOptionsTypeNone);
      CFRelease(manager);
      manager = nullptr;
    }
    for(auto& d : down) d = 0;
    keys.reset();
  }
};
