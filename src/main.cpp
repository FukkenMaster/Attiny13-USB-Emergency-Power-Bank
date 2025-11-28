#include <Arduino.h>
#include <Every.h> // Every for Arduino, by Alan Grover

#define GRID_POWER 3 // Input
#define SWITCH 4     // Input
#define OUTPUT 0     // Output
#define POLL_FREQUENCY_GRIDPOWER 2000
#define POLL_FREQUENCY_SWITCH 100

static Every switchTimer(POLL_FREQUENCY_SWITCH);
static Every gridpowerTimer(POLL_FREQUENCY_GRIDPOWER);

boolean memoryState;
boolean switchState;
boolean gridpowerState = 1;
boolean outputState = 0;

// this function polls the gridPower and sets gridpowerState
boolean pollGridPower()
{
  // poll the grid power state
  boolean currentGridpowerState = digitalRead(GRID_POWER);
  // if the grid power is the same do nothing (return 0)
  if (currentGridpowerState == gridpowerState)
  {
    return 0;
  }
  // if the grid power state has changed trigger an event (return 1)
  else
  {
    // update the gridpowerState to the new value
    gridpowerState = currentGridpowerState;
    return 1;
  }
}

// this function polls the switch sensor and sets switchState
boolean pollSwitch()
{
  // poll the switch
  boolean currentSwitchState = digitalRead(SWITCH);
  // if the switch is in the same state as before do nothing (return 0)
  if (currentSwitchState == switchState)
  {
    return 0;
  }
  // if the switch state has changed trigger an event (return 1)
  else
  {
    // update the switchState to the new value
    switchState = currentSwitchState;
    return 1;
  }
}

void provideOutput(boolean newState)
{
  newState ? digitalWrite(OUTPUT, HIGH) : digitalWrite(OUTPUT, LOW);
}

void provideOutput()
{
  outputState ? digitalWrite(OUTPUT, HIGH) : digitalWrite(OUTPUT, LOW);
}

void enterBlackout()
{
  // write last output state to memory
  memoryState = outputState;
  provideOutput(1);
}

void exitBlackout()
{
  // read last output state from memory
  provideOutput(memoryState);
}

// this function flips outputState value and calls provideOutput()
void flipOutput()
{
  outputState = !outputState;
  provideOutput();
}

void setup()
{
  // setup pin modes
  pinMode(SWITCH, INPUT);
  pinMode(GRID_POWER, INPUT);
  pinMode(OUTPUT, OUTPUT);
  // read initialize boolean flags
  pollSwitch();
  pollGridPower();
  provideOutput();
}

void loop()
{
  if (switchTimer())
  {
    if (pollSwitch())
    {
      // if switch has changed the state - flip the output
      flipOutput();
    }
  }
  if (gridpowerTimer())
  {
    if (pollGridPower())
    {
      // if grid power changed to 1 - read output state from memory
      // if grid power changed to 0 set the output to 1
      gridpowerState ? exitBlackout() : enterBlackout();
    }
  }
}
