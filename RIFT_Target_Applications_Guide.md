# RIFT: How It Works with Target Applications

## Executive Summary

**RIFT** (Rift is a Flexible Translator) is a governance-first compiler toolchain designed to build programming languages and target applications with memory safety, policy enforcement, and deterministic execution. Unlike traditional compilers, RIFT enforces governance at every stage—from tokenization to bytecode generation—ensuring that only governed code compiles and executes.

---

## 1. Core Architecture Overview

### 1.1 The RIFT Ecosystem Components

```
┌─────────────────────────────────────────────────────────────────┐
│                     RIFT ECOSYSTEM                              │
├─────────────────────────────────────────────────────────────────┤
│  LibRIFT    │ Pattern-matching engine, automaton-based         │
│  RIFTLang   │ DSL generator with policy enforcement            │
│  NLINK      │ Intelligent linker with state minimization       │
│  GosiLang   │ Polyglot driver for cross-language communication │
└─────────────────────────────────────────────────────────────────┘
```

### 1.2 Target Application Integration Model

RIFT integrates with target applications through a **governance contract** defined in `.riftrc` configuration files:

```toml
# .riftrc.toml — RIFT Governance File
[project]
name = "target_application"
version = "1.0.0"
governance_mode = "classical"  # or "quantum"

[memory]
alignment = "span<row>"
default_bytes = 4096
mutable = true

[languages]
allowed = ["c", "h", "riftlang"]
entrypoint = "src/main.c"

[policies]
trust_level = 3
cryptographic_attestation = true
enforce_zero_recursion = true
```

---

## 2. How RIFT Processes Target Applications

### 2.1 The Compilation Pipeline

```
┌─────────────┐    ┌─────────────┐    ┌─────────────┐    ┌─────────────┐
│   Source    │───▶│   Token     │───▶│     AST     │───▶│   Policy    │
│   Files     │    │  Stream     │    │  Generation │    │ Validation  │
└─────────────┘    └─────────────┘    └─────────────┘    └──────┬──────┘
                                                                  │
┌─────────────┐    ┌─────────────┐    ┌─────────────┐            │
│   Target    │◀───│   NLINK     │◀───│  Bytecode   │◀───────────┘
│  Executable │    │  Linking    │    │  Generation │
└─────────────┘    └─────────────┘    └─────────────┘
```

### 2.2 Stage-by-Stage Processing

#### Stage 1: Preprocessing & Policy Loading
- Load `.riftrc` governance configuration
- Validate memory alignment requirements
- Check trust levels and cryptographic attestations
- **Enforcement**: All policies loaded before any compilation begins

#### Stage 2: Tokenization (Lexical Analysis)
- Convert source code into token stream
- Apply token triplet structure: `(token_memory, token_type, token_value)`
- **Key Principle**: Memory declared BEFORE type, type BEFORE value

```rift
// RIFT Token Structure
token = (token_memory, token_type, token_value)

// Example: Classical Mode
align span<row> { bytes: 4096 }  // Memory first
type INT = { bit_width: 32 }      // Type second
x := 42                            // Value last
```

#### Stage 3: Parsing (AST Generation)
- Bottom-up parser with BFS traversal
- Generate Abstract Syntax Tree (AST)
- Validate AST integrity with `validate_ast()`
- Track source locations for error reporting

#### Stage 4: Policy Validation
- Apply `ResultMatrix2x2` validation framework
- Enforce 85% policy validation threshold
- Real-time policy violation detection
- **Critical**: No code proceeds without passing governance checks

#### Stage 5: Bytecode Generation
- Convert validated AST to bytecode
- Apply memory alignment constraints
- Generate `.rift.ast.json` and `.rift.astb` formats

#### Stage 6: NLINK Integration
- Post-parse state minimization using Myhill-Nerode equivalence
- Dependency graph resolution
- Component linking with automaton optimization

#### Stage 7: Target Executable Generation
- Platform-specific binary generation
- Link with LibRIFT runtime
- Output: `.exe`, `.dll`, `.so`, or `.a` files

---

## 3. Memory Governance Model

### 3.1 Memory-First Philosophy

RIFT reverses traditional language design:

| Traditional Approach | RIFT Approach |
|---------------------|---------------|
| Type → Value → Memory | Memory → Type → Value |
| Storage-centric | Governance-centric |
| Runtime errors | Compile-time enforcement |

### 3.2 Memory Span Types

```rift
// Classical Mode Spans
span<fixed>       // Fixed-size allocation
span<row>         // Row-major continuous memory
span<continuous>  // Expandable continuous blocks

// Quantum Mode Spans
span<superposed>  // Superposition-capable memory
span<entangled>   // Entangled memory links
```

### 3.3 Memory Alignment Rules

| Mode | Alignment | Use Case |
|------|-----------|----------|
| Classical | 4096-bit fixed | Deterministic, sequential execution |
| Quantum | 8-qubit dynamic | Parallel, superposition execution |

---

## 4. Dual Execution Modes

### 4.1 Classical Mode

**Characteristics:**
- Sequential, deterministic execution
- Immediate type checking
- Locked concurrency (simulated via semaphores)
- Strict 4096-bit alignment
- `:=` immediate binding operator

```rift
!govern classic {
  token_memory: { alignment: fixed(4096), phase: deterministic },
  token_type: { inference: static, checking: eager },
  token_value: { binding: immediate, resolution: eager }
}
```

### 4.2 Quantum Mode

**Characteristics:**
- Parallel, concurrent execution
- Deferred type checking
- Phase-locked true parallelism
- Dynamic 8-qubit alignment
- `=:` deferred binding operator

```rift
!govern quantum {
  token_memory: { alignment: dynamic(8), phase: probabilistic },
  token_type: { inference: dynamic, checking: lazy },
  token_value: { binding: deferred, resolution: context_dependent }
}
```

---

## 5. Target Application Examples

### 5.1 Safety-Critical System (Classical Mode)

```rift
// Airflow control system - Safety critical
!govern classic

[project]
name = "airflow_control"
governance_mode = "classical"

[memory]
alignment = "span<fixed>"
default_bytes = 4096

[policies]
trust_level = 4
enforce_zero_recursion = true
semantic_fingerprint_required = true

// Main control logic
align span<fixed> {
  direction: right -> left,
  bytes: 4096,
  type: continuous
}

type SensorReading = {
  pressure: FLOAT,
  flow_rate: FLOAT,
  timestamp: INT
}

fn control_loop() -> Result {
  reading := sensor.read()
  policy_enforce(reading)  // Immediate validation
  return process(reading)
}
```

### 5.2 Distributed Consensus System (Quantum Mode)

```rift
// Distributed consensus - Quantum mode
!govern quantum

[memory]
alignment = "span<superposed>"
type: entangled

// Consensus nodes in superposition
align span<superposed> {
  direction: bidirectional,
  bytes: dynamic,
  type: entangled
}

type ConsensusNode = {
  id: QINT,
  vote =: superpose(0, 1),  // Deferred binding
  weight: FLOAT
}

fn reach_consensus(nodes: [ConsensusNode]) -> QINT {
  // Entangle all nodes
  entangle(nodes) {
    mode: bidirectional,
    collapse: synchronized
  }
  
  // Observe to collapse to consensus
  result := observe(nodes)
  return result
}
```

---

## 6. Integration with Existing Codebases

### 6.1 Polyglot Support via GosiLang

RIFT can interface with existing languages:

```rift
[interop]
gosi_enabled = true
allowed_foreign_langs = ["python", "rust", "c"]
libpolycalls = true
sandbox_legacy = true
```

### 6.2 Gradual Migration Path

1. **Phase 1**: Add `.riftrc` governance to existing project
2. **Phase 2**: Wrap critical functions with RIFT policy enforcement
3. **Phase 3**: Incrementally rewrite modules in RIFTLang
4. **Phase 4**: Full NLINK integration for optimized builds

---

## 7. Policy Enforcement Mechanisms

### 7.1 ResultMatrix2x2 Framework

```
                    Policy Met
                 Yes          No
            ┌─────────┬─────────┐
     Yes    │ Success │ Violation│
Code        │  (OK)   │  (WARN) │
Valid       ├─────────┼─────────┤
     No     │  Error  │  Error  │
            │ (FAIL)  │ (FAIL)  │
            └─────────┴─────────┘
```

**Threshold**: 85% policy validation required for compilation success

### 7.2 Trust Levels

| Level | Description | Use Case |
|-------|-------------|----------|
| 0 | Unverified | Development only |
| 1 | Basic checks | Internal tools |
| 2 | Standard validation | General applications |
| 3 | Enhanced verification | Production systems |
| 4 | Cryptographic attestation | Safety-critical |

---

## 8. Build and Deployment Workflow

```bash
# Step 1: Initialize RIFT project
rift init --template=classic my_app

# Step 2: Write governed code
cat > main.rift << 'EOF'
!govern classic
align span<row> { bytes: 4096 }
type INT = { bit_width: 32 }
main := fn() { print("Hello, RIFT!") }
EOF

# Step 3: Compile with governance
riftlang.exe -o my_app main.rift --govern=./.riftrc

# Step 4: Run in specified mode
./my_app --mode=classic

# Step 5: Verify policy compliance
rift verify --report=my_app.report
```

---

## 9. Key Differentiators

| Feature | Traditional Compilers | RIFT |
|---------|----------------------|------|
| Governance | Add-on/linter | Core architecture |
| Memory Model | Storage-first | Governance-first |
| Policy Enforcement | Post-compilation | Pre-compilation |
| Execution Modes | Single | Classical + Quantum |
| Safety Guarantees | Best-effort | Contract-based |
| Cross-language | FFI/bindings | Native polyglot |

---

## 10. Summary

RIFT transforms how target applications are built by embedding governance into every compilation stage. Through its memory-first philosophy, dual execution modes, and policy enforcement framework, RIFT ensures that:

1. **Only governed code compiles** — Policies are enforced before execution
2. **Memory safety is guaranteed** — Alignment and access rules are validated
3. **Intent is preserved** — Source truth matches bytecode truth
4. **Cross-language integration is seamless** — GosiLang enables polyglot communication
5. **Safety-critical requirements are met** — Cryptographic attestation and trust levels

**RIFT doesn't just compile code—it compiles belief into verified, governed execution.**

---

*"Govern yourself. Like a human. Like a RIFTer."*
