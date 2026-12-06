# StateMachineLib
A simple State Machine library for embedded microcontrollers.

Originally inspired by [rppelayo's finite state machine library](https://github.com/rppelayo/FiniteStateMachine).

## Features
- **Typed Contexts**: Supports user-defined contexts that encapsulates all relevant data and functionality needed for state callbacks, minimizing the need for accessing global variables or functions on callbacks.
- **Finite State Machine (FSM)**: A simple state machine, allows operation of predefined set of states, each with customizable `enter`, `update`, and `exit` function pointers. 
- **Hierarchical State Machine (HSM)**: An extended FSM with support for nested states. States can inherit common behaviors from parent states while maintaining their own unique logic.
- **State Controller**: A core component responsible for managing state transitions. Used internally by both FSM and HSM classes. Can utilize this class to define their own custom state machines, offering flexibility for handling transitions and state logic.

## Examples
|Example|Pattern|Description|
|---|---|---|
|`examples/FSM`|FSM|Minimal multi-file Finite State Machine|
|`examples/FSM-Blink`|FSM|single-file contextless LED blinker|
|`examples/FSM-TrafficLight`|FSM|Timed traffic light controller with emergency override|
|`examples/HSM`|HSM|Minimal multi-file Hierarchical State Machine|
|`examples/HSM-MotorController`|HSM|Motor controller using an active group for fault monitoring|

## Upgrading from v3.x
- `FiniteStateMachine` and `HierarchicalStateMachine` public APIs remain compatible
- `StateCoordinator` is now marked **deprecated** in `v4.0.0`. Consider migrating to `StateController` if working with custom State Machines.
