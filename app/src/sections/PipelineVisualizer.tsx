import { useState } from 'react';
import { Card, CardContent, CardHeader, CardTitle, CardDescription } from '@/components/ui/card';
import { Button } from '@/components/ui/button';
import { Progress } from '@/components/ui/progress';
import { 
  FileCode, 
  Hash, 
  GitBranch, 
  ShieldCheck, 
  Binary, 
  Link2, 
  Play, 
  RotateCcw,
  CheckCircle2
} from 'lucide-react';

interface Stage {
  id: string;
  name: string;
  description: string;
  icon: React.ReactNode;
  status: 'pending' | 'running' | 'completed' | 'error';
  details: string[];
}

const initialStages: Stage[] = [
  {
    id: 'preprocess',
    name: 'Preprocessing',
    description: 'Load governance config & policies',
    icon: <FileCode className="w-5 h-5" />,
    status: 'pending',
    details: ['Load .riftrc.toml', 'Validate memory alignment', 'Check trust levels']
  },
  {
    id: 'tokenize',
    name: 'Tokenization',
    description: 'Convert source to token stream',
    icon: <Hash className="w-5 h-5" />,
    status: 'pending',
    details: ['Apply triplet structure', 'Memory → Type → Value', 'Validate token boundaries']
  },
  {
    id: 'parse',
    name: 'Parsing',
    description: 'Generate AST with BFS traversal',
    icon: <GitBranch className="w-5 h-5" />,
    status: 'pending',
    details: ['Bottom-up parser', 'AST generation', 'Integrity validation']
  },
  {
    id: 'policy',
    name: 'Policy Validation',
    description: 'Apply ResultMatrix2x2 framework',
    icon: <ShieldCheck className="w-5 h-5" />,
    status: 'pending',
    details: ['85% validation threshold', 'Real-time violation detection', 'Governance enforcement']
  },
  {
    id: 'bytecode',
    name: 'Bytecode Generation',
    description: 'Convert AST to executable bytecode',
    icon: <Binary className="w-5 h-5" />,
    status: 'pending',
    details: ['Memory alignment constraints', 'Generate .rift.ast.json', 'Generate .rift.astb']
  },
  {
    id: 'link',
    name: 'NLINK Integration',
    description: 'State minimization & linking',
    icon: <Link2 className="w-5 h-5" />,
    status: 'pending',
    details: ['Myhill-Nerode equivalence', 'Dependency resolution', 'Automaton optimization']
  }
];

export function PipelineVisualizer() {
  const [stages, setStages] = useState<Stage[]>(initialStages);
  const [isRunning, setIsRunning] = useState(false);
  const [currentStage, setCurrentStage] = useState(0);
  const [completed, setCompleted] = useState(false);

  const runPipeline = async () => {
    setIsRunning(true);
    setCompleted(false);
    
    for (let i = 0; i < stages.length; i++) {
      setCurrentStage(i);
      
      setStages(prev => prev.map((stage, idx) => ({
        ...stage,
        status: idx === i ? 'running' : idx < i ? 'completed' : 'pending'
      })));
      
      await new Promise(resolve => setTimeout(resolve, 1500));
    }
    
    setStages(prev => prev.map(stage => ({ ...stage, status: 'completed' })));
    setCompleted(true);
    setIsRunning(false);
  };

  const resetPipeline = () => {
    setStages(initialStages);
    setCurrentStage(0);
    setCompleted(false);
    setIsRunning(false);
  };

  const getStatusColor = (status: Stage['status']) => {
    switch (status) {
      case 'completed': return 'text-green-400 border-green-500/50 bg-green-500/10';
      case 'running': return 'text-cyan-400 border-cyan-500/50 bg-cyan-500/10 animate-pulse';
      case 'error': return 'text-red-400 border-red-500/50 bg-red-500/10';
      default: return 'text-slate-500 border-slate-700 bg-slate-800/30';
    }
  };

  return (
    <div className="space-y-6">
      <Card className="bg-slate-900/50 border-slate-800">
        <CardHeader>
          <div className="flex items-center justify-between">
            <div>
              <CardTitle className="text-blue-400">RIFT Compilation Pipeline</CardTitle>
              <CardDescription className="text-slate-400">
                7-stage governance-enforced compilation process
              </CardDescription>
            </div>
            <div className="flex gap-2">
              <Button
                onClick={runPipeline}
                disabled={isRunning}
                className="bg-cyan-600 hover:bg-cyan-700 text-white"
              >
                <Play className="w-4 h-4 mr-2" />
                {isRunning ? 'Running...' : 'Run Pipeline'}
              </Button>
              <Button
                onClick={resetPipeline}
                variant="outline"
                className="border-slate-700 text-slate-300"
              >
                <RotateCcw className="w-4 h-4 mr-2" />
                Reset
              </Button>
            </div>
          </div>
        </CardHeader>
        <CardContent>
          {isRunning && (
            <div className="mb-6">
              <div className="flex justify-between text-sm text-slate-400 mb-2">
                <span>Progress</span>
                <span>{Math.round((currentStage / stages.length) * 100)}%</span>
              </div>
              <Progress value={(currentStage / stages.length) * 100} className="h-2" />
            </div>
          )}

          {completed && (
            <div className="mb-6 p-4 rounded-lg bg-green-500/10 border border-green-500/50 flex items-center gap-3">
              <CheckCircle2 className="w-6 h-6 text-green-400" />
              <div>
                <div className="font-semibold text-green-400">Compilation Successful</div>
                <div className="text-sm text-slate-400">All governance policies validated. Target executable generated.</div>
              </div>
            </div>
          )}

          <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-4">
            {stages.map((stage, index) => (
              <div
                key={stage.id}
                className={`p-4 rounded-lg border transition-all duration-300 ${getStatusColor(stage.status)}`}
              >
                <div className="flex items-start gap-3">
                  <div className={`p-2 rounded-md ${stage.status === 'running' ? 'bg-cyan-500/20 animate-pulse' : 'bg-slate-800/50'}`}>
                    {stage.icon}
                  </div>
                  <div className="flex-1">
                    <div className="flex items-center gap-2">
                      <span className="font-semibold">{stage.name}</span>
                      {stage.status === 'completed' && <CheckCircle2 className="w-4 h-4 text-green-400" />}
                      {stage.status === 'running' && <div className="w-4 h-4 border-2 border-cyan-400 border-t-transparent rounded-full animate-spin" />}
                    </div>
                    <div className="text-xs opacity-80 mt-1">{stage.description}</div>
                    
                    {(stage.status === 'running' || stage.status === 'completed') && (
                      <ul className="mt-3 space-y-1">
                        {stage.details.map((detail, idx) => (
                          <li key={idx} className="text-xs flex items-center gap-1">
                            <span className="text-cyan-400">•</span>
                            {detail}
                          </li>
                        ))}
                      </ul>
                    )}
                  </div>
                </div>
                <div className="mt-3 text-xs font-mono opacity-60">
                  Stage {index + 1} of {stages.length}
                </div>
              </div>
            ))}
          </div>
        </CardContent>
      </Card>

      <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
        <Card className="bg-slate-900/50 border-slate-800">
          <CardHeader>
            <CardTitle className="text-cyan-400">Pipeline Flow</CardTitle>
          </CardHeader>
          <CardContent>
            <div className="space-y-3">
              {stages.map((stage, index) => (
                <div key={stage.id} className="flex items-center gap-3">
                  <div className="w-8 h-8 rounded-full bg-slate-800 flex items-center justify-center text-sm font-mono text-slate-400">
                    {index + 1}
                  </div>
                  <div className="flex-1 p-3 rounded-lg bg-slate-800/50 border border-slate-700">
                    <div className="font-medium text-slate-200">{stage.name}</div>
                    <div className="text-xs text-slate-500">{stage.description}</div>
                  </div>
                  {index < stages.length - 1 && (
                    <div className="hidden lg:block text-slate-600">→</div>
                  )}
                </div>
              ))}
            </div>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardHeader>
            <CardTitle className="text-purple-400">Key Principles</CardTitle>
          </CardHeader>
          <CardContent>
            <div className="space-y-4">
              <div className="p-4 rounded-lg bg-purple-900/20 border border-purple-800/50">
                <h4 className="font-semibold text-purple-400 mb-2">Governance Before Execution</h4>
                <p className="text-sm text-slate-400">
                  All policies are enforced during preprocessing, before any compilation begins. 
                  This ensures macro expansion, type-value binding, and memory allocation already 
                  conform to governance rules.
                </p>
              </div>
              
              <div className="p-4 rounded-lg bg-cyan-900/20 border border-cyan-800/50">
                <h4 className="font-semibold text-cyan-400 mb-2">Memory-First Architecture</h4>
                <p className="text-sm text-slate-400">
                  Memory must be declared and aligned before type declaration. Type must be 
                  declared before value assignment. This reverses traditional language design 
                  for better governance.
                </p>
              </div>
              
              <div className="p-4 rounded-lg bg-green-900/20 border border-green-800/50">
                <h4 className="font-semibold text-green-400 mb-2">85% Validation Threshold</h4>
                <p className="text-sm text-slate-400">
                  The ResultMatrix2x2 framework requires 85% policy validation for compilation 
                  success. This ensures high confidence in generated code without being overly 
                  restrictive.
                </p>
              </div>
            </div>
          </CardContent>
        </Card>
      </div>
    </div>
  );
}
