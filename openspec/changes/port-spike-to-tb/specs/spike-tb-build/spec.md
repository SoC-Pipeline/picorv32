## ADDED Requirements

### Requirement: Makefile supports tb build target
The spike/su/Makefile SHALL support a `tb` target that builds firmware for testbench execution.

#### Scenario: Build tb target
- **WHEN** user runs `make tb` in verif/spike/su/
- **THEN** Makefile generates tb-compatible ELF, BIN, and VMEM files
- **AND** Output files are placed in build/tb/ directory

### Requirement: UART output address is configurable
The firmware SHALL support configurable UART output address via compile-time flags.

#### Scenario: Default Spike build
- **WHEN** building without TB_BUILD flag
- **THEN** UART_BASE is set to 0x11000000

#### Scenario: TB build
- **WHEN** building with TB_BUILD=1 flag
- **THEN** UART_BASE is overridden to 0x10000000

### Requirement: Test report mechanism is swappable
The firmware SHALL support both HTIF and tb control-code test reporting.

#### Scenario: Spike test report
- **WHEN** building without TB_BUILD flag
- **THEN** test_pass() writes to tohost (HTIF protocol)

#### Scenario: TB test report
- **WHEN** building with TB_BUILD=1 flag
- **THEN** test_pass() writes 0x83 to 0x10000000
- **AND** test_pass() writes 0x00 to 0x10000000 to terminate

### Requirement: Link script supports tb memory layout
The build system SHALL support tb-specific link script with 0x10000 base address.

#### Scenario: TB link
- **WHEN** building with TB_BUILD=1 flag
- **THEN** program is linked at 0x10000 base address
- **AND** vmem file is generated with correct offset for $readmemh

### Requirement: Testbench execution is automated
The tb Makefile SHALL support automated testbench build and execution.

#### Scenario: Run test
- **WHEN** user runs `make run` in verif/spike/su/tb/
- **THEN** firmware is built
- **AND** testbench.vvp is generated
- **AND** simulation executes and reports results
