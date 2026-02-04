import { useState } from 'react';
import { Card, CardContent, CardHeader, CardTitle, CardDescription } from '@/components/ui/card';
import { Tabs, TabsList, TabsTrigger } from '@/components/ui/tabs';
import { Button } from '@/components/ui/button';
import { Badge } from '@/components/ui/badge';
import { Textarea } from '@/components/ui/textarea';
import { 
  Play, 
  Copy, 
  CheckCircle2, 
  Terminal,
  Cpu,
  Sparkles,
  Code2,
  FileCode
} from 'lucide-react';

const examplePrograms = {
  classical: `!govern classic

[project]
name = "hello_rift"
version = "1.0.0"
governance_mode = "classical"

[memory]
alignment = "span<row>"
default_bytes = 4096

// Memory declaration first
align span<row> {
  direction: right -> left,
  bytes: 4096,
  type: continuous
}

// Type declaration second
type INT = { bit_width: 32 }
type STRING = { encoding: "utf-8" }

// Function definition
fn greet(name: STRING) -> STRING {
  return "Hello, " + name + "!"
}

// Main entry point
fn main() -> INT {
  message := greet("RIFTer")
  print(message)
  return 0
}`,

  quantum: `!govern quantum

[project]
name = "quantum_demo"
version = "0.1.0"
governance_mode = "quantum"

[memory]
alignment = "span<superposed>"
type = "entangled"

// Quantum memory declaration
align span<superposed> {
  direction: bidirectional,
  bytes: dynamic,
  type: entangled
}

// Quantum type declaration
type QINT = { 
  bit_width: 32,
  superposition: enabled
}

// Create superposition
fn create_qubit() -> QINT {
  q =: superpose(0, 1)
  return q
}

// Entangle two qubits
fn entangle_pair(a: QINT, b: QINT) -> (QINT, QINT) {
  entangle(a, b) {
    mode: bidirectional,
    collapse: synchronized
  }
  return (a, b)
}

// Main entry point
fn main() -> QINT {
  q1 =: create_qubit()
  q2 =: create_qubit()
  
  (e1, e2) := entangle_pair(q1, q2)
  
  result := observe(e1)
  return result
}`,

  governance: `# .riftrc.toml - RIFT Governance File

[project]
name = "safety_critical_app"
description = "Safety-critical C module"
version = "0.3.7"
governance_mode = "classical"

[memory]
alignment = "span<row>"
default_bytes = 4096
mutable = true

[types]
pointer_width = 64
default_signed = true
endianness = "explicit"

[languages]
allowed = ["c", "h", "riftlang"]
entrypoint = "src/main.c"

[modules]
root = "src/"
include = ["*.c", "*.h"]
exclude = ["test/", "legacy/"]

[policies]
trust_level = 4
cryptographic_attestation = true
enforce_zero_recursion = true
semantic_fingerprint_required = true

[governance.contracts]
memory_governance = true
token_validation = "strict"
runtime_policy_enforcement = true
audit_trail = true

[interop]
gosi_enabled = true
allowed_foreign_langs = ["python", "rust"]
libpolycalls = true`,

  tokens: `// RIFT Token Examples

// Classical Token (Memory → Type → Value)
align span<row> { bytes: 4096 }
type INT = { bit_width: 32 }
x := 42  // Immediate binding

// Classical Token with explicit memory
align span<fixed> { 
  direction: right -> left,
  bytes: 4096 
}
type FLOAT = { bit_width: 64 }
pi := 3.14159

// Array token
align span<continuous> { 
  type: continuous,
  bytes: 8192 
}
type ARRAY<INT> = { size: 10 }
numbers := [1, 2, 3, 4, 5]

// Quantum Token (Superposition)
align span<superposed> { 
  direction: bidirectional,
  bytes: dynamic 
}
type QINT = { 
  bit_width: 32,
  superposition: enabled 
}
q =: superpose(0, 1)  // Deferred binding

// Entangled Token
align span<entangled> { type: entangled }
type QROLE = { entanglement: enabled }
role_a =: entangle(role_b) {
  mode: bidirectional,
  collapse: synchronized
}`
};

export function CodeEditor() {
  const [code, setCode] = useState(examplePrograms.classical);
  const [output, setOutput] = useState('');
  const [isCompiling, setIsCompiling] = useState(false);
  const [copied, setCopied] = useState(false);
  const [activeTab, setActiveTab] = useState('classical');

  const handleCompile = async () => {
    setIsCompiling(true);
    setOutput('');
    
    // Simulate compilation steps
    const steps = [
      '> riftlang.exe -o demo_app main.rift --govern=./.riftrc',
      '[1/7] Loading governance configuration...',
      '[2/7] Tokenizing source code...',
      '[3/7] Generating AST...',
      '[4/7] Validating policies (ResultMatrix2x2)...',
      '      Policy validation: 92% (threshold: 85%) ✓',
      '[5/7] Generating bytecode...',
      '[6/7] NLINK integration...',
      '[7/7] Linking target executable...',
      '',
      '✓ Compilation successful!',
      '  Output: demo_app.exe',
      '  Size: 24.5 KB',
      '  Policies: 7/7 validated',
      '',
      '> ./demo_app --mode=classical',
      'Hello, RIFTer!'
    ];
    
    for (const step of steps) {
      await new Promise(resolve => setTimeout(resolve, 400));
      setOutput(prev => prev + step + '\n');
    }
    
    setIsCompiling(false);
  };

  const handleCopy = () => {
    navigator.clipboard.writeText(code);
    setCopied(true);
    setTimeout(() => setCopied(false), 2000);
  };

  const loadExample = (key: keyof typeof examplePrograms) => {
    setCode(examplePrograms[key]);
    setActiveTab(key);
    setOutput('');
  };

  return (
    <div className="space-y-6">
      <Card className="bg-slate-900/50 border-slate-800">
        <CardHeader>
          <div className="flex items-center justify-between">
            <div>
              <CardTitle className="text-pink-400 flex items-center gap-2">
                <Terminal className="w-5 h-5" />
                RIFT Code Editor
              </CardTitle>
              <CardDescription className="text-slate-400">
                Write and compile RIFTLang code
              </CardDescription>
            </div>
            <div className="flex gap-2">
              <Button
                onClick={handleCopy}
                variant="outline"
                className="border-slate-700 text-slate-300"
              >
                {copied ? <CheckCircle2 className="w-4 h-4 mr-2" /> : <Copy className="w-4 h-4 mr-2" />}
                {copied ? 'Copied!' : 'Copy'}
              </Button>
              <Button
                onClick={handleCompile}
                disabled={isCompiling}
                className="bg-pink-600 hover:bg-pink-700 text-white"
              >
                <Play className="w-4 h-4 mr-2" />
                {isCompiling ? 'Compiling...' : 'Compile & Run'}
              </Button>
            </div>
          </div>
        </CardHeader>
        <CardContent>
          <Tabs value={activeTab} onValueChange={(v) => loadExample(v as keyof typeof examplePrograms)} className="space-y-4">
            <TabsList className="bg-slate-800/50 flex-wrap">
              <TabsTrigger value="classical" className="flex items-center gap-1">
                <Cpu className="w-3 h-3" />
                Classical
              </TabsTrigger>
              <TabsTrigger value="quantum" className="flex items-center gap-1">
                <Sparkles className="w-3 h-3" />
                Quantum
              </TabsTrigger>
              <TabsTrigger value="governance" className="flex items-center gap-1">
                <FileCode className="w-3 h-3" />
                Governance
              </TabsTrigger>
              <TabsTrigger value="tokens" className="flex items-center gap-1">
                <Code2 className="w-3 h-3" />
                Tokens
              </TabsTrigger>
            </TabsList>

            <div className="grid grid-cols-1 lg:grid-cols-2 gap-4">
              <div>
                <div className="flex items-center justify-between mb-2">
                  <span className="text-sm text-slate-400">Source Code</span>
                  <Badge variant="outline" className="text-xs">
                    {activeTab === 'classical' && <span className="text-cyan-400">Classical Mode</span>}
                    {activeTab === 'quantum' && <span className="text-purple-400">Quantum Mode</span>}
                    {activeTab === 'governance' && <span className="text-orange-400">.riftrc.toml</span>}
                    {activeTab === 'tokens' && <span className="text-green-400">Token Examples</span>}
                  </Badge>
                </div>
                <Textarea
                  value={code}
                  onChange={(e) => setCode(e.target.value)}
                  className="min-h-[400px] font-mono text-sm bg-slate-950 border-slate-800 text-slate-300 resize-none"
                  spellCheck={false}
                />
              </div>

              <div>
                <div className="flex items-center justify-between mb-2">
                  <span className="text-sm text-slate-400">Terminal Output</span>
                  {output && (
                    <Badge variant="outline" className="text-xs text-green-400 border-green-500/50">
                      <CheckCircle2 className="w-3 h-3 mr-1" />
                      Success
                    </Badge>
                  )}
                </div>
                <div className="min-h-[400px] p-4 rounded-lg bg-slate-950 border border-slate-800 font-mono text-sm text-slate-400 overflow-auto">
                  {output ? (
                    <pre className="whitespace-pre-wrap">{output}</pre>
                  ) : (
                    <div className="flex items-center justify-center h-full text-slate-600">
                      <div className="text-center">
                        <Terminal className="w-8 h-8 mx-auto mb-2 opacity-50" />
                        <p>Click "Compile & Run" to see output</p>
                      </div>
                    </div>
                  )}
                </div>
              </div>
            </div>
          </Tabs>
        </CardContent>
      </Card>

      <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-4">
        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Cpu className="w-5 h-5 text-cyan-400" />
              <h3 className="font-semibold text-slate-200">Classical Syntax</h3>
            </div>
            <code className="text-sm text-cyan-400">x := 42</code>
            <p className="text-xs text-slate-500 mt-1">Immediate binding with :=</p>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Sparkles className="w-5 h-5 text-purple-400" />
              <h3 className="font-semibold text-slate-200">Quantum Syntax</h3>
            </div>
            <code className="text-sm text-purple-400">x =: superpose(0, 1)</code>
            <p className="text-xs text-slate-500 mt-1">Deferred binding with =:</p>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <FileCode className="w-5 h-5 text-orange-400" />
              <h3 className="font-semibold text-slate-200">Governance</h3>
            </div>
            <code className="text-sm text-orange-400">!govern classic</code>
            <p className="text-xs text-slate-500 mt-1">Declare execution mode</p>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Code2 className="w-5 h-5 text-green-400" />
              <h3 className="font-semibold text-slate-200">Memory First</h3>
            </div>
            <code className="text-sm text-green-400">align span&lt;row&gt;</code>
            <p className="text-xs text-slate-500 mt-1">Declare memory before type</p>
          </CardContent>
        </Card>
      </div>
    </div>
  );
}
