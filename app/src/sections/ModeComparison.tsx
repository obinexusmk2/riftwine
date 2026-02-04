import { useState } from 'react';
import { Card, CardContent, CardHeader, CardTitle, CardDescription } from '@/components/ui/card';
import { Tabs, TabsContent, TabsList, TabsTrigger } from '@/components/ui/tabs';
import { Badge } from '@/components/ui/badge';
import { Switch } from '@/components/ui/switch';
import { Label } from '@/components/ui/label';
import { 
  Cpu, 
  Sparkles, 
  Clock,
  Zap,
  Shield,
  ArrowRightLeft
} from 'lucide-react';

interface Feature {
  name: string;
  classical: string;
  quantum: string;
  description: string;
}

const features: Feature[] = [
  {
    name: 'Memory Alignment',
    classical: '4096-bit fixed',
    quantum: '8-qubit dynamic',
    description: 'How memory is allocated and aligned'
  },
  {
    name: 'Type Checking',
    classical: 'Immediate, eager',
    quantum: 'Deferred, lazy',
    description: 'When type validation occurs'
  },
  {
    name: 'Value Assignment',
    classical: ':= (immediate)',
    quantum: '=: (deferred)',
    description: 'Binding operator and timing'
  },
  {
    name: 'Resolution',
    classical: 'Deterministic',
    quantum: 'Probabilistic (Bayesian DAG)',
    description: 'How values are resolved'
  },
  {
    name: 'Concurrency',
    classical: 'Locked (semaphore)',
    quantum: 'Phase-locked (true parallel)',
    description: 'How parallel execution is handled'
  },
  {
    name: 'Policy Enforcement',
    classical: 'At assignment time',
    quantum: 'At observation time',
    description: 'When governance policies are applied'
  },
  {
    name: 'Error Handling',
    classical: 'Compile-time errors',
    quantum: 'Runtime entropy errors',
    description: 'When errors are detected'
  },
  {
    name: 'Execution Model',
    classical: 'Sequential',
    quantum: 'Parallel/Superposed',
    description: 'How code executes'
  }
];

const classicalExample = `!govern classic {
  token_memory: {
    alignment: fixed(4096),
    phase: deterministic
  },
  token_type: {
    inference: static,
    checking: eager
  },
  token_value: {
    binding: immediate,
    resolution: eager
  }
}

// Memory declaration first
align span<row> {
  direction: right -> left,
  bytes: 4096,
  type: continuous
}

// Type declaration second
type INT = { bit_width: 32 }

// Value assignment last
x := 42  // Immediate binding
y := x + 1  // Type checked immediately`;

const quantumExample = `!govern quantum {
  token_memory: {
    alignment: dynamic(8),
    phase: probabilistic
  },
  token_type: {
    inference: dynamic,
    checking: lazy
  },
  token_value: {
    binding: deferred,
    resolution: context_dependent
  }
}

// Memory declaration first
align span<superposed> {
  direction: bidirectional,
  bytes: dynamic,
  type: entangled
}

// Type declaration second
type QINT = { 
  bit_width: 32,
  superposition: enabled
}

// Value assignment last
y =: superpose(1, 2, 3)  // Deferred binding
observe(y)  // Triggers policy enforcement
y.collapse()  // Explicit collapse`;

export function ModeComparison() {
  const [showDiff, setShowDiff] = useState(true);

  return (
    <div className="space-y-6">
      <Card className="bg-slate-900/50 border-slate-800">
        <CardHeader>
          <div className="flex items-center justify-between">
            <div>
              <CardTitle className="text-purple-400 flex items-center gap-2">
                <ArrowRightLeft className="w-5 h-5" />
                Classical vs Quantum Mode
              </CardTitle>
              <CardDescription className="text-slate-400">
                Compare RIFT's dual execution models
              </CardDescription>
            </div>
            <div className="flex items-center gap-4">
              <div className="flex items-center gap-2">
                <Switch
                  id="show-diff"
                  checked={showDiff}
                  onCheckedChange={setShowDiff}
                />
                <Label htmlFor="show-diff" className="text-sm text-slate-400">
                  Highlight Differences
                </Label>
              </div>
            </div>
          </div>
        </CardHeader>
        <CardContent>
          <Tabs defaultValue="comparison" className="space-y-4">
            <TabsList className="bg-slate-800/50">
              <TabsTrigger value="comparison">Feature Comparison</TabsTrigger>
              <TabsTrigger value="examples">Code Examples</TabsTrigger>
              <TabsTrigger value="governance">Governance Directives</TabsTrigger>
            </TabsList>

            <TabsContent value="comparison">
              <div className="overflow-x-auto">
                <table className="w-full">
                  <thead>
                    <tr className="border-b border-slate-700">
                      <th className="text-left p-3 text-slate-400 font-medium">Feature</th>
                      <th className="text-left p-3 text-cyan-400 font-medium">
                        <div className="flex items-center gap-2">
                          <Cpu className="w-4 h-4" />
                          Classical Mode
                        </div>
                      </th>
                      <th className="text-left p-3 text-purple-400 font-medium">
                        <div className="flex items-center gap-2">
                          <Sparkles className="w-4 h-4" />
                          Quantum Mode
                        </div>
                      </th>
                    </tr>
                  </thead>
                  <tbody>
                    {features.map((feature, idx) => (
                      <tr 
                        key={idx} 
                        className={`border-b border-slate-800 ${
                          showDiff && feature.classical !== feature.quantum 
                            ? 'bg-yellow-500/5' 
                            : ''
                        }`}
                      >
                        <td className="p-3">
                          <div className="font-medium text-slate-300">{feature.name}</div>
                          <div className="text-xs text-slate-500">{feature.description}</div>
                        </td>
                        <td className="p-3">
                          <Badge variant="outline" className="border-cyan-500/50 text-cyan-400">
                            {feature.classical}
                          </Badge>
                        </td>
                        <td className="p-3">
                          <Badge variant="outline" className="border-purple-500/50 text-purple-400">
                            {feature.quantum}
                          </Badge>
                        </td>
                      </tr>
                    ))}
                  </tbody>
                </table>
              </div>
            </TabsContent>

            <TabsContent value="examples">
              <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
                <div>
                  <div className="flex items-center gap-2 mb-3">
                    <Cpu className="w-5 h-5 text-cyan-400" />
                    <h3 className="font-semibold text-cyan-400">Classical Mode Example</h3>
                  </div>
                  <div className="p-4 rounded-lg bg-slate-950 border border-slate-800 overflow-x-auto">
                    <pre className="text-sm font-mono">
                      <code className="text-cyan-400">{classicalExample}</code>
                    </pre>
                  </div>
                  <div className="mt-3 p-3 rounded-lg bg-cyan-900/20 border border-cyan-800/50">
                    <div className="text-sm text-cyan-400 font-semibold mb-1">Key Characteristics</div>
                    <ul className="text-xs text-slate-400 space-y-1">
                      <li>• Deterministic execution path</li>
                      <li>• Immediate error detection</li>
                      <li>• Predictable memory layout</li>
                      <li>• Best for safety-critical systems</li>
                    </ul>
                  </div>
                </div>

                <div>
                  <div className="flex items-center gap-2 mb-3">
                    <Sparkles className="w-5 h-5 text-purple-400" />
                    <h3 className="font-semibold text-purple-400">Quantum Mode Example</h3>
                  </div>
                  <div className="p-4 rounded-lg bg-slate-950 border border-slate-800 overflow-x-auto">
                    <pre className="text-sm font-mono">
                      <code className="text-purple-400">{quantumExample}</code>
                    </pre>
                  </div>
                  <div className="mt-3 p-3 rounded-lg bg-purple-900/20 border border-purple-800/50">
                    <div className="text-sm text-purple-400 font-semibold mb-1">Key Characteristics</div>
                    <ul className="text-xs text-slate-400 space-y-1">
                      <li>• Superposition and entanglement support</li>
                      <li>• Deferred resolution until observation</li>
                      <li>• True parallel execution</li>
                      <li>• Best for distributed/quantum systems</li>
                    </ul>
                  </div>
                </div>
              </div>
            </TabsContent>

            <TabsContent value="governance">
              <div className="grid grid-cols-1 md:grid-cols-2 gap-6">
                <Card className="bg-cyan-900/10 border-cyan-800/50">
                  <CardHeader>
                    <CardTitle className="text-cyan-400 text-lg">Classical Governance</CardTitle>
                  </CardHeader>
                  <CardContent className="space-y-4">
                    <div className="p-3 rounded-lg bg-slate-950 border border-slate-800">
                      <code className="text-sm font-mono text-cyan-400">
{`!govern classic {
  token_memory: {
    alignment: fixed(4096),
    access: [CREATE, READ, UPDATE, DELETE],
    phase: deterministic
  },
  
  token_type: {
    inference: static,
    checking: eager,
    casting: explicit
  },
  
  token_value: {
    binding: immediate,
    resolution: eager,
    validation: static
  },
  
  policy_enforcement: {
    timing: immediate,
    violation: error,
    recovery: none
  }
}`}
                      </code>
                    </div>
                  </CardContent>
                </Card>

                <Card className="bg-purple-900/10 border-purple-800/50">
                  <CardHeader>
                    <CardTitle className="text-purple-400 text-lg">Quantum Governance</CardTitle>
                  </CardHeader>
                  <CardContent className="space-y-4">
                    <div className="p-3 rounded-lg bg-slate-950 border border-slate-800">
                      <code className="text-sm font-mono text-purple-400">
{`!govern quantum {
  token_memory: {
    alignment: dynamic(8),
    access: [CREATE, READ, UPDATE, 
             DELETE, SUPERPOSE, ENTANGLE],
    phase: probabilistic
  },
  
  token_type: {
    inference: dynamic,
    checking: lazy,
    casting: implicit
  },
  
  token_value: {
    binding: deferred,
    resolution: context_dependent,
    validation: entropy_threshold(0.25)
  },
  
  policy_enforcement: {
    timing: deferred,
    violation: warning,
    recovery: auto_collapse
  }
}`}
                      </code>
                    </div>
                  </CardContent>
                </Card>
              </div>
            </TabsContent>
          </Tabs>
        </CardContent>
      </Card>

      <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Clock className="w-5 h-5 text-cyan-400" />
              <h3 className="font-semibold text-slate-200">When to Use Classical</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Safety-critical systems</li>
              <li>• Real-time applications</li>
              <li>• Deterministic requirements</li>
              <li>• Traditional computing tasks</li>
            </ul>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Zap className="w-5 h-5 text-purple-400" />
              <h3 className="font-semibold text-slate-200">When to Use Quantum</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Distributed consensus</li>
              <li>• Probabilistic algorithms</li>
              <li>• Parallel optimization</li>
              <li>• Quantum-inspired computing</li>
            </ul>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-2">
              <Shield className="w-5 h-5 text-green-400" />
              <h3 className="font-semibold text-slate-200">Mode Switching</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Compile-time selection</li>
              <li>• No runtime hybrid mode</li>
              <li>• Explicit governance required</li>
              <li>• Clear separation of concerns</li>
            </ul>
          </CardContent>
        </Card>
      </div>
    </div>
  );
}
