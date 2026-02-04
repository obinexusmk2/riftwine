import { useState } from 'react';
import { Card, CardContent, CardHeader, CardTitle, CardDescription } from '@/components/ui/card';
import { Tabs, TabsContent, TabsList, TabsTrigger } from '@/components/ui/tabs';
import { Badge } from '@/components/ui/badge';
import { Input } from '@/components/ui/input';
import { Label } from '@/components/ui/label';
import { 
  Box, 
  Tag, 
  Database, 
  ArrowRight,
  Layers,
  Cpu,
  Sparkles
} from 'lucide-react';

interface Token {
  memory: string;
  type: string;
  value: string;
  mode: 'classical' | 'quantum';
}

const exampleTokens: Token[] = [
  { memory: 'span<row> 4096b', type: 'INT', value: '42', mode: 'classical' },
  { memory: 'span<fixed> 4096b', type: 'FLOAT', value: '3.14', mode: 'classical' },
  { memory: 'span<continuous>', type: 'ARRAY', value: '[1, 2, 3]', mode: 'classical' },
  { memory: 'span<superposed> 8q', type: 'QBYTE', value: 'superpose(0, 1)', mode: 'quantum' },
  { memory: 'span<entangled>', type: 'QROLE', value: 'entangled(A, B)', mode: 'quantum' },
];

const memoryTypes = {
  classical: [
    { name: 'span<fixed>', desc: 'Fixed-size allocation', align: '4096-bit' },
    { name: 'span<row>', desc: 'Row-major continuous', align: '4096-bit' },
    { name: 'span<continuous>', desc: 'Expandable blocks', align: '4096-bit' },
  ],
  quantum: [
    { name: 'span<superposed>', desc: 'Superposition-capable', align: '8-qubit' },
    { name: 'span<entangled>', desc: 'Entangled memory links', align: '8-qubit' },
  ]
};

const tokenTypes = {
  classical: ['INT', 'FLOAT', 'STRING', 'ARRAY', 'VECTOR', 'MAP', 'ROLE', 'MASK', 'OP'],
  quantum: ['QBYTE', 'QINT', 'QROLE', 'QMATRIX']
};

export function TokenPlayground() {
  const [selectedToken, setSelectedToken] = useState<Token>(exampleTokens[0]);
  const [customMemory, setCustomMemory] = useState('span<row>');
  const [customType, setCustomType] = useState('INT');
  const [customValue, setCustomValue] = useState('42');
  const [mode] = useState<'classical' | 'quantum'>('classical');

  return (
    <div className="space-y-6">
      <Card className="bg-slate-900/50 border-slate-800">
        <CardHeader>
          <CardTitle className="text-green-400 flex items-center gap-2">
            <Layers className="w-5 h-5" />
            Token Architecture Playground
          </CardTitle>
          <CardDescription className="text-slate-400">
            Explore RIFT's triplet token structure: Memory → Type → Value
          </CardDescription>
        </CardHeader>
        <CardContent>
          <Tabs defaultValue="explorer" className="space-y-4">
            <TabsList className="bg-slate-800/50">
              <TabsTrigger value="explorer">Token Explorer</TabsTrigger>
              <TabsTrigger value="builder">Token Builder</TabsTrigger>
              <TabsTrigger value="comparison">Mode Comparison</TabsTrigger>
            </TabsList>

            <TabsContent value="explorer" className="space-y-4">
              <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
                <div className="space-y-3">
                  <h3 className="text-sm font-semibold text-slate-300">Example Tokens</h3>
                  {exampleTokens.map((token, idx) => (
                    <button
                      key={idx}
                      onClick={() => setSelectedToken(token)}
                      className={`w-full p-3 rounded-lg border text-left transition-all ${
                        selectedToken === token
                          ? 'border-green-500/50 bg-green-500/10'
                          : 'border-slate-700 bg-slate-800/30 hover:bg-slate-800/50'
                      }`}
                    >
                      <div className="flex items-center justify-between">
                        <span className="font-mono text-sm">{token.type} {token.value}</span>
                        <Badge variant="outline" className={
                          token.mode === 'classical' 
                            ? 'border-cyan-500/50 text-cyan-400' 
                            : 'border-purple-500/50 text-purple-400'
                        }>
                          {token.mode}
                        </Badge>
                      </div>
                      <div className="text-xs text-slate-500 mt-1">{token.memory}</div>
                    </button>
                  ))}
                </div>

                <div className="p-6 rounded-lg bg-slate-800/50 border border-slate-700">
                  <h3 className="text-sm font-semibold text-slate-300 mb-4">Token Structure</h3>
                  
                  <div className="space-y-4">
                    <div className="p-4 rounded-lg bg-cyan-900/20 border border-cyan-800/50">
                      <div className="flex items-center gap-2 mb-2">
                        <Database className="w-4 h-4 text-cyan-400" />
                        <span className="text-xs font-semibold text-cyan-400">token_memory</span>
                      </div>
                      <div className="font-mono text-lg text-slate-200">{selectedToken.memory}</div>
                      <div className="text-xs text-slate-500 mt-1">
                        Must be declared FIRST - defines alignment and governance
                      </div>
                    </div>

                    <div className="flex justify-center">
                      <ArrowRight className="text-slate-600 rotate-90" />
                    </div>

                    <div className="p-4 rounded-lg bg-purple-900/20 border border-purple-800/50">
                      <div className="flex items-center gap-2 mb-2">
                        <Tag className="w-4 h-4 text-purple-400" />
                        <span className="text-xs font-semibold text-purple-400">token_type</span>
                      </div>
                      <div className="font-mono text-lg text-slate-200">{selectedToken.type}</div>
                      <div className="text-xs text-slate-500 mt-1">
                        Must be valid within the memory's span
                      </div>
                    </div>

                    <div className="flex justify-center">
                      <ArrowRight className="text-slate-600 rotate-90" />
                    </div>

                    <div className="p-4 rounded-lg bg-green-900/20 border border-green-800/50">
                      <div className="flex items-center gap-2 mb-2">
                        <Box className="w-4 h-4 text-green-400" />
                        <span className="text-xs font-semibold text-green-400">token_value</span>
                      </div>
                      <div className="font-mono text-lg text-slate-200">{selectedToken.value}</div>
                      <div className="text-xs text-slate-500 mt-1">
                        Permitted only after governance and context align
                      </div>
                    </div>
                  </div>

                  <div className="mt-4 p-3 rounded-lg bg-slate-900/50 border border-slate-800">
                    <div className="text-xs text-slate-400 mb-1">RIFT Syntax</div>
                    <code className="text-sm font-mono text-cyan-400">
                      {selectedToken.mode === 'classical' ? 'x := ' : 'x =: '}
                      {selectedToken.value}
                    </code>
                  </div>
                </div>
              </div>
            </TabsContent>

            <TabsContent value="builder" className="space-y-4">
              <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
                <div className="space-y-3">
                  <Label className="text-cyan-400 flex items-center gap-2">
                    <Database className="w-4 h-4" />
                    1. Memory Declaration
                  </Label>
                  <select
                    value={customMemory}
                    onChange={(e) => setCustomMemory(e.target.value)}
                    className="w-full p-2 rounded-lg bg-slate-800 border border-slate-700 text-slate-200"
                  >
                    {[...memoryTypes.classical, ...memoryTypes.quantum].map(m => (
                      <option key={m.name} value={m.name}>{m.name}</option>
                    ))}
                  </select>
                  <div className="text-xs text-slate-500">
                    {memoryTypes.classical.find(m => m.name === customMemory)?.desc || 
                     memoryTypes.quantum.find(m => m.name === customMemory)?.desc}
                  </div>
                </div>

                <div className="space-y-3">
                  <Label className="text-purple-400 flex items-center gap-2">
                    <Tag className="w-4 h-4" />
                    2. Type Declaration
                  </Label>
                  <select
                    value={customType}
                    onChange={(e) => setCustomType(e.target.value)}
                    className="w-full p-2 rounded-lg bg-slate-800 border border-slate-700 text-slate-200"
                  >
                    {[...tokenTypes.classical, ...tokenTypes.quantum].map(t => (
                      <option key={t} value={t}>{t}</option>
                    ))}
                  </select>
                  <div className="text-xs text-slate-500">
                    Must be valid within {customMemory} span
                  </div>
                </div>

                <div className="space-y-3">
                  <Label className="text-green-400 flex items-center gap-2">
                    <Box className="w-4 h-4" />
                    3. Value Assignment
                  </Label>
                  <Input
                    value={customValue}
                    onChange={(e) => setCustomValue(e.target.value)}
                    className="bg-slate-800 border-slate-700 text-slate-200"
                    placeholder="Enter value..."
                  />
                  <div className="text-xs text-slate-500">
                    Use {mode === 'classical' ? ':=' : '=:'} for binding
                  </div>
                </div>
              </div>

              <div className="p-6 rounded-lg bg-slate-800/50 border border-slate-700">
                <h3 className="text-sm font-semibold text-slate-300 mb-4">Generated Token</h3>
                <div className="font-mono text-lg">
                  <span className="text-cyan-400">{customMemory}</span>
                  <span className="text-slate-500"> → </span>
                  <span className="text-purple-400">{customType}</span>
                  <span className="text-slate-500"> → </span>
                  <span className="text-green-400">{customValue}</span>
                </div>
                <div className="mt-4 p-3 rounded-lg bg-slate-900/50">
                  <code className="text-cyan-400">
                    align {customMemory} {'{'} bytes: 4096 {'}'}<br/>
                    type {customType} = {'{'} bit_width: 32 {'}'}<br/>
                    x {mode === 'classical' ? ':=' : '=:'} {customValue}
                  </code>
                </div>
              </div>
            </TabsContent>

            <TabsContent value="comparison" className="space-y-4">
              <div className="grid grid-cols-1 md:grid-cols-2 gap-6">
                <div className="p-6 rounded-lg bg-cyan-900/20 border border-cyan-800/50">
                  <div className="flex items-center gap-2 mb-4">
                    <Cpu className="w-5 h-5 text-cyan-400" />
                    <h3 className="font-semibold text-cyan-400">Classical Mode</h3>
                  </div>
                  <ul className="space-y-2 text-sm text-slate-300">
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400">•</span>
                      <span><strong>Sequential</strong> execution</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400">•</span>
                      <span><strong>Immediate</strong> type checking</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400">•</span>
                      <span><strong>4096-bit</strong> alignment</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400">•</span>
                      <span><strong>:=</strong> immediate binding</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400">•</span>
                      <span><strong>Locked</strong> concurrency</span>
                    </li>
                  </ul>
                </div>

                <div className="p-6 rounded-lg bg-purple-900/20 border border-purple-800/50">
                  <div className="flex items-center gap-2 mb-4">
                    <Sparkles className="w-5 h-5 text-purple-400" />
                    <h3 className="font-semibold text-purple-400">Quantum Mode</h3>
                  </div>
                  <ul className="space-y-2 text-sm text-slate-300">
                    <li className="flex items-start gap-2">
                      <span className="text-purple-400">•</span>
                      <span><strong>Parallel</strong> execution</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-purple-400">•</span>
                      <span><strong>Deferred</strong> type checking</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-purple-400">•</span>
                      <span><strong>8-qubit</strong> alignment</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-purple-400">•</span>
                      <span><strong>=:</strong> deferred binding</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-purple-400">•</span>
                      <span><strong>Phase-locked</strong> concurrency</span>
                    </li>
                  </ul>
                </div>
              </div>
            </TabsContent>
          </Tabs>
        </CardContent>
      </Card>
    </div>
  );
}
