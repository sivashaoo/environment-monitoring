// Run from the repository root with the command in README.md.
#include "../code/EnvironmentMonitor/Monitor.h"
#include <cassert>
#include <cstdio>

int main() {
  Monitor m;
  assert(!m.alarm() && !m.led() && !m.buzzer(0));
  assert(!m.readMotion(true, 59999));
  assert(!m.readMotion(true, 60000) && !m.pirReady);
  assert(!m.readMotion(false, 60100) && m.pirReady);
  assert(m.readMotion(true, 60200) && m.led() && !m.buzzer(60200));
  assert(!m.readMotion(true, 60300) && m.events == 1);
  m.readMotion(false, 60400);
  assert(m.readMotion(true, 60500) && m.events == 2);
  m.readMotion(false, 60600);
  assert(!m.led());

  assert(m.sample(40, 50, 61000) && m.hot && m.led());
  assert(m.buzzer(61000) && m.buzzer(61149) && !m.buzzer(61150));
  assert(m.buzzer(63000));
  assert(!m.readMute(true, 63001));
  assert(!m.readMute(false, 63008));
  assert(!m.readMute(true, 63012));
  assert(!m.readMute(true, 63041));
  assert(m.readMute(true, 63042) && m.muted && m.led() && !m.buzzer(63042));
  m.sample(39, 79, 63500);
  assert(m.hot && !m.wet && m.muted);
  m.sample(39, 80, 66000);
  assert(m.hot && m.wet && !m.muted && m.buzzer(66000));
  assert(!m.readMute(true, 66005));  // held button cannot mute a new alarm
  m.sample(38, 77, 68500);
  assert(!m.hot && m.wet);
  m.sample(38, 75, 71000);
  assert(!m.alarm() && !m.led());

  m.sample(42, 40, 73500);
  assert(!m.sample(NAN, 40, 76000) && m.hot);
  assert(!m.sample(24, 101, 78500) && !m.fault);
  assert(!m.sample(24, NAN, 81000) && m.fault && m.hot);
  assert(m.sample(24, 50, 83500) && !m.alarm() && !m.failures);
  Monitor wrap;
  wrap.sample(42, 50, UINT32_MAX - 50);
  assert(wrap.buzzer(30) && !wrap.buzzer(120));
  wrap.readMute(true, UINT32_MAX - 10);
  assert(wrap.readMute(true, 20));
  wrap.sample(20, 20, 2300);
  assert(!wrap.muted);
  std::puts("Monitor logic checks passed");
}
