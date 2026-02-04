import { useState } from 'react';
import { Tabs, TabsContent, TabsList, TabsTrigger } from '@/components/ui/tabs';
import { Card, CardContent, CardDescription, CardHeader, CardTitle } from '@/components/ui/card';
import { Badge } from '@/components/ui/badge';
import { Code2, Cpu, Shield, Workflow, Zap, BookOpen, Terminal, Layers } from 'lucide-react';
import { PipelineVisualizer } from '@/sections/PipelineVisualizer';
import { TokenPlayground } from '@/sections/TokenPlayground';
import { ModeComparison } from '@/sections/ModeComparison';
import { PolicyEnforcer } from '@/sections/PolicyEnforcer';
import { CodeEditor } from '@/sections/CodeEditor';
import { GovernanceConfig } from '@/sections/GovernanceConfig';

function App() {
  const [activeTab, setActiveTab] = useState('overview');

  return (
    <div className="min-h-screen bg-gradient-to-br from-slate-950 via-slate-900 to-slate-950 text-slate-100">
      {/* Header */}
      <header className="border-b border-slate-800 bg-slate-950/80 backdrop-blur-md sticky top-0 z-50">
        <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-4">
          <div className="flex items-center justify-between">
            <div className="flex items-center gap-3">
              <div className="w-10 h-10 rounded-lg bg-gradient-to-br from-cyan-500 to-blue-600 flex items-center justify-center">
                <Code2 className="w-6 h-6 text-white" />
              </div>
              <div>
                <h1 className="text-xl font-bold bg-gradient-to-r from-cyan-400 to-blue-400 bg-clip-text text-transparent">
                  RIFT
                </h1>
                <p className="text-xs text-slate-400">Rift is a Flexible Translator</p>
              </div>
            </div>
            <div className="flex items-center gap-2">
              <Badge variant="outline" className="border-cyan-500/50 text-cyan-400">
                <Shield className="w-3 h-3 mr-1" />
                Governance-First
              </Badge>
              <Badge variant="outline" className="border-purple-500/50 text-purple-400">
                <Cpu className="w-3 h-3 mr-1" />
                Dual Mode
              </Badge>
            </div>
          </div>
        </div>
      </header>

      {/* Main Content */}
      <main className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8">
        <Tabs value={activeTab} onValueChange={setActiveTab} className="space-y-6">
          <TabsList className="grid grid-cols-2 md:grid-cols-4 lg:grid-cols-7 gap-2 bg-slate-900/50 p-2">
            <TabsTrigger value="overview" className="data-[state=active]:bg-cyan-500/20 data-[state=active]:text-cyan-400">
              <BookOpen className="w-4 h-4 mr-2" />
              Overview
            </TabsTrigger>
            <TabsTrigger value="pipeline" className="data-[state=active]:bg-blue-500/20 data-[state=active]:text-blue-400">
              <Workflow className="w-4 h-4 mr-2" />
              Pipeline
            </TabsTrigger>
            <TabsTrigger value="tokens" className="data-[state=active]:bg-green-500/20 data-[state=active]:text-green-400">
              <Layers className="w-4 h-4 mr-2" />
              Tokens
            </TabsTrigger>
            <TabsTrigger value="modes" className="data-[state=active]:bg-purple-500/20 data-[state=active]:text-purple-400">
              <Zap className="w-4 h-4 mr-2" />
              Modes
            </TabsTrigger>
            <TabsTrigger value="policies" className="data-[state=active]:bg-orange-500/20 data-[state=active]:text-orange-400">
              <Shield className="w-4 h-4 mr-2" />
              Policies
            </TabsTrigger>
            <TabsTrigger value="editor" className="data-[state=active]:bg-pink-500/20 data-[state=active]:text-pink-400">
              <Terminal className="w-4 h-4 mr-2" />
              Editor
            </TabsTrigger>
            <TabsTrigger value="config" className="data-[state=active]:bg-yellow-500/20 data-[state=active]:text-yellow-400">
              <Cpu className="w-4 h-4 mr-2" />
              Config
            </TabsTrigger>
          </TabsList>

          {/* Overview Tab */}
          <TabsContent value="overview" className="space-y-6">
            <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
              <Card className="bg-slate-900/50 border-slate-800">
                <CardHeader>
                  <CardTitle className="text-cyan-400">What is RIFT?</CardTitle>
                  <CardDescription className="text-slate-400">
                    A governance-first compiler toolchain
                  </CardDescription>
                </CardHeader>
                <CardContent className="space-y-4">
                  <p className="text-slate-300">
                    <strong className="text-cyan-400">RIFT</strong> (Rift is a Flexible Translator) 
                    is a compiler toolchain that embeds governance into every stage of compilation. 
                    Unlike traditional compilers, RIFT enforces that <em>only governed code compiles</em>.
                  </p>
                  <div className="grid grid-cols-2 gap-3">
                    <div className="p-3 rounded-lg bg-slate-800/50 border border-slate-700">
                      <div className="text-2xl font-bold text-cyan-400">Memory-First</div>
                      <div className="text-sm text-slate-400">Declare memory before type</div>
                    </div>
                    <div className="p-3 rounded-lg bg-slate-800/50 border border-slate-700">
                      <div className="text-2xl font-bold text-purple-400">Dual Mode</div>
                      <div className="text-sm text-slate-400">Classical & Quantum</div>
                    </div>
                    <div className="p-3 rounded-lg bg-slate-800/50 border border-slate-700">
                      <div className="text-2xl font-bold text-green-400">Policy-Driven</div>
                      <div className="text-sm text-slate-400">85% validation threshold</div>
                    </div>
                    <div className="p-3 rounded-lg bg-slate-800/50 border border-slate-700">
                      <div className="text-2xl font-bold text-orange-400">Polyglot</div>
                      <div className="text-sm text-slate-400">Cross-language support</div>
                    </div>
                  </div>
                </CardContent>
              </Card>

              <Card className="bg-slate-900/50 border-slate-800">
                <CardHeader>
                  <CardTitle className="text-purple-400">Core Philosophy</CardTitle>
                  <CardDescription className="text-slate-400">
                    The RIFTer's Way
                  </CardDescription>
                </CardHeader>
                <CardContent className="space-y-4">
                  <blockquote className="border-l-4 border-cyan-500 pl-4 italic text-slate-300">
                    "Govern yourself. Like a human. Like a RIFTer."
                  </blockquote>
                  <ul className="space-y-2 text-slate-300">
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400 mt-1">•</span>
                      <span><strong>Governance over Chaos</strong> — Every system must be governed, not guessed</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400 mt-1">•</span>
                      <span><strong>Intention Embedded</strong> — Code reflects purpose</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400 mt-1">•</span>
                      <span><strong>Safety as First-Class</strong> — Not an afterthought</span>
                    </li>
                    <li className="flex items-start gap-2">
                      <span className="text-cyan-400 mt-1">•</span>
                      <span><strong>Careful Binding</strong> — Bindings are acts of care</span>
                    </li>
                  </ul>
                </CardContent>
              </Card>
            </div>

            <Card className="bg-slate-900/50 border-slate-800">
              <CardHeader>
                <CardTitle className="text-green-400">RIFT Ecosystem</CardTitle>
              </CardHeader>
              <CardContent>
                <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-4">
                  <div className="p-4 rounded-lg bg-gradient-to-br from-cyan-900/30 to-cyan-950/30 border border-cyan-800/50">
                    <h3 className="font-bold text-cyan-400 mb-2">LibRIFT</h3>
                    <p className="text-sm text-slate-400">Pattern-matching engine with automaton-based transformations</p>
                  </div>
                  <div className="p-4 rounded-lg bg-gradient-to-br from-purple-900/30 to-purple-950/30 border border-purple-800/50">
                    <h3 className="font-bold text-purple-400 mb-2">RIFTLang</h3>
                    <p className="text-sm text-slate-400">DSL generator with policy enforcement and AST management</p>
                  </div>
                  <div className="p-4 rounded-lg bg-gradient-to-br from-green-900/30 to-green-950/30 border border-green-800/50">
                    <h3 className="font-bold text-green-400 mb-2">NLINK</h3>
                    <p className="text-sm text-slate-400">Intelligent linker with state machine minimization</p>
                  </div>
                  <div className="p-4 rounded-lg bg-gradient-to-br from-orange-900/30 to-orange-950/30 border border-orange-800/50">
                    <h3 className="font-bold text-orange-400 mb-2">GosiLang</h3>
                    <p className="text-sm text-slate-400">Polyglot driver for cross-language communication</p>
                  </div>
                </div>
              </CardContent>
            </Card>

            <Card className="bg-slate-900/50 border-slate-800">
              <CardHeader>
                <CardTitle className="text-blue-400">Token Architecture</CardTitle>
                <CardDescription className="text-slate-400">
                  Memory → Type → Value (in that order)
                </CardDescription>
              </CardHeader>
              <CardContent>
                <div className="flex flex-col md:flex-row items-center justify-center gap-4 p-6">
                  <div className="px-6 py-4 rounded-lg bg-cyan-900/30 border border-cyan-700 text-center">
                    <div className="text-cyan-400 font-mono text-sm mb-1">token_memory</div>
                    <div className="text-slate-300 text-xs">Alignment & Governance</div>
                  </div>
                  <div className="text-slate-500 text-2xl">→</div>
                  <div className="px-6 py-4 rounded-lg bg-purple-900/30 border border-purple-700 text-center">
                    <div className="text-purple-400 font-mono text-sm mb-1">token_type</div>
                    <div className="text-slate-300 text-xs">Classification</div>
                  </div>
                  <div className="text-slate-500 text-2xl">→</div>
                  <div className="px-6 py-4 rounded-lg bg-green-900/30 border border-green-700 text-center">
                    <div className="text-green-400 font-mono text-sm mb-1">token_value</div>
                    <div className="text-slate-300 text-xs">Data & Meaning</div>
                  </div>
                </div>
              </CardContent>
            </Card>
          </TabsContent>

          {/* Pipeline Tab */}
          <TabsContent value="pipeline">
            <PipelineVisualizer />
          </TabsContent>

          {/* Tokens Tab */}
          <TabsContent value="tokens">
            <TokenPlayground />
          </TabsContent>

          {/* Modes Tab */}
          <TabsContent value="modes">
            <ModeComparison />
          </TabsContent>

          {/* Policies Tab */}
          <TabsContent value="policies">
            <PolicyEnforcer />
          </TabsContent>

          {/* Editor Tab */}
          <TabsContent value="editor">
            <CodeEditor />
          </TabsContent>

          {/* Config Tab */}
          <TabsContent value="config">
            <GovernanceConfig />
          </TabsContent>
        </Tabs>
      </main>

      {/* Footer */}
      <footer className="border-t border-slate-800 mt-12 py-6">
        <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 text-center text-slate-500 text-sm">
          <p>RIFT — Rift is a Flexible Translator</p>
          <p className="mt-1">Governance-First Compiler Toolchain</p>
        </div>
      </footer>
    </div>
  );
}

export default App;
