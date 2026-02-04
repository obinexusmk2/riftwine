import { useState } from 'react';
import { Card, CardContent, CardHeader, CardTitle, CardDescription } from '@/components/ui/card';
import { Button } from '@/components/ui/button';
import { Progress } from '@/components/ui/progress';
import { Badge } from '@/components/ui/badge';
import { 
  Shield, 
  CheckCircle2, 
  XCircle, 
  AlertTriangle,
  Lock,
  Eye,
  FileCheck,
  Activity
} from 'lucide-react';

interface Policy {
  id: string;
  name: string;
  description: string;
  status: 'pass' | 'fail' | 'pending';
  weight: number;
}

const initialPolicies: Policy[] = [
  { id: 'memory', name: 'Memory Alignment', description: '4096-bit alignment verified', status: 'pending', weight: 15 },
  { id: 'type', name: 'Type Safety', description: 'All types validated', status: 'pending', weight: 20 },
  { id: 'trust', name: 'Trust Level', description: 'Minimum level 3 required', status: 'pending', weight: 15 },
  { id: 'crypto', name: 'Cryptographic Attestation', description: 'Signature verified', status: 'pending', weight: 10 },
  { id: 'recursion', name: 'Zero Recursion', description: 'No recursive calls detected', status: 'pending', weight: 15 },
  { id: 'semantic', name: 'Semantic Fingerprint', description: 'Hash matches declaration', status: 'pending', weight: 15 },
  { id: 'thread', name: 'Thread Safety', description: 'Lock ordering validated', status: 'pending', weight: 10 },
];

export function PolicyEnforcer() {
  const [policies, setPolicies] = useState<Policy[]>(initialPolicies);
  const [isValidating, setIsValidating] = useState(false);
  const [validationComplete, setValidationComplete] = useState(false);

  const validationThreshold = 85;
  const currentScore = policies.reduce((acc, p) => 
    acc + (p.status === 'pass' ? p.weight : 0), 0
  );

  const runValidation = async () => {
    setIsValidating(true);
    setValidationComplete(false);
    
    // Reset policies
    setPolicies(prev => prev.map(p => ({ ...p, status: 'pending' })));
    
    for (let i = 0; i < policies.length; i++) {
      await new Promise(resolve => setTimeout(resolve, 600));
      
      setPolicies(prev => prev.map((p, idx) => {
        if (idx === i) {
          // Simulate some policies failing randomly for demo
          const shouldPass = Math.random() > 0.15 || i < 4;
          return { ...p, status: shouldPass ? 'pass' : 'fail' };
        }
        return p;
      }));
    }
    
    setIsValidating(false);
    setValidationComplete(true);
  };

  const resetValidation = () => {
    setPolicies(initialPolicies);
    setValidationComplete(false);
    setIsValidating(false);
  };

  const getStatusIcon = (status: Policy['status']) => {
    switch (status) {
      case 'pass':
        return <CheckCircle2 className="w-5 h-5 text-green-400" />;
      case 'fail':
        return <XCircle className="w-5 h-5 text-red-400" />;
      default:
        return <div className="w-5 h-5 rounded-full border-2 border-slate-600" />;
    }
  };

  const getStatusColor = (status: Policy['status']) => {
    switch (status) {
      case 'pass':
        return 'border-green-500/50 bg-green-500/10';
      case 'fail':
        return 'border-red-500/50 bg-red-500/10';
      default:
        return 'border-slate-700 bg-slate-800/30';
    }
  };

  return (
    <div className="space-y-6">
      <Card className="bg-slate-900/50 border-slate-800">
        <CardHeader>
          <div className="flex items-center justify-between">
            <div>
              <CardTitle className="text-orange-400 flex items-center gap-2">
                <Shield className="w-5 h-5" />
                Policy Enforcement Engine
              </CardTitle>
              <CardDescription className="text-slate-400">
                ResultMatrix2x2 validation framework with 85% threshold
              </CardDescription>
            </div>
            <div className="flex gap-2">
              <Button
                onClick={runValidation}
                disabled={isValidating}
                className="bg-orange-600 hover:bg-orange-700 text-white"
              >
                <Activity className="w-4 h-4 mr-2" />
                {isValidating ? 'Validating...' : 'Run Validation'}
              </Button>
              <Button
                onClick={resetValidation}
                variant="outline"
                className="border-slate-700 text-slate-300"
              >
                Reset
              </Button>
            </div>
          </div>
        </CardHeader>
        <CardContent className="space-y-6">
          {/* Score Display */}
          <div className="p-6 rounded-lg bg-slate-800/50 border border-slate-700">
            <div className="flex items-center justify-between mb-4">
              <div>
                <div className="text-sm text-slate-400">Validation Score</div>
                <div className="text-3xl font-bold text-slate-200">
                  {currentScore}%
                </div>
              </div>
              <div className="text-right">
                <div className="text-sm text-slate-400">Threshold</div>
                <div className="text-3xl font-bold text-orange-400">
                  {validationThreshold}%
                </div>
              </div>
            </div>
            
            <Progress 
              value={currentScore} 
              className={`h-3 ${
                currentScore >= validationThreshold 
                  ? 'bg-green-500/20' 
                  : 'bg-red-500/20'
              }`}
            />
            
            <div className="flex justify-between mt-2 text-xs text-slate-500">
              <span>0%</span>
              <span className="text-orange-400">Threshold: {validationThreshold}%</span>
              <span>100%</span>
            </div>

            {validationComplete && (
              <div className={`mt-4 p-4 rounded-lg border flex items-center gap-3 ${
                currentScore >= validationThreshold
                  ? 'bg-green-500/10 border-green-500/50'
                  : 'bg-red-500/10 border-red-500/50'
              }`}>
                {currentScore >= validationThreshold ? (
                  <>
                    <CheckCircle2 className="w-6 h-6 text-green-400" />
                    <div>
                      <div className="font-semibold text-green-400">Validation Passed</div>
                      <div className="text-sm text-slate-400">
                        All critical policies met. Compilation may proceed.
                      </div>
                    </div>
                  </>
                ) : (
                  <>
                    <AlertTriangle className="w-6 h-6 text-red-400" />
                    <div>
                      <div className="font-semibold text-red-400">Validation Failed</div>
                      <div className="text-sm text-slate-400">
                        Policy violations detected. Compilation blocked.
                      </div>
                    </div>
                  </>
                )}
              </div>
            )}
          </div>

          {/* Policy List */}
          <div className="grid grid-cols-1 md:grid-cols-2 gap-3">
            {policies.map((policy) => (
              <div
                key={policy.id}
                className={`p-4 rounded-lg border transition-all ${getStatusColor(policy.status)}`}
              >
                <div className="flex items-start gap-3">
                  {getStatusIcon(policy.status)}
                  <div className="flex-1">
                    <div className="flex items-center justify-between">
                      <span className="font-medium text-slate-200">{policy.name}</span>
                      <Badge variant="outline" className="text-xs">
                        {policy.weight}%
                      </Badge>
                    </div>
                    <div className="text-xs text-slate-500 mt-1">{policy.description}</div>
                  </div>
                </div>
              </div>
            ))}
          </div>
        </CardContent>
      </Card>

      {/* ResultMatrix2x2 Explanation */}
      <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
        <Card className="bg-slate-900/50 border-slate-800">
          <CardHeader>
            <CardTitle className="text-blue-400">ResultMatrix2x2 Framework</CardTitle>
          </CardHeader>
          <CardContent>
            <div className="grid grid-cols-2 gap-2">
              <div className="p-3 text-center text-sm text-slate-500 border-b border-r border-slate-700">
                Code Valid → Policy Met?
              </div>
              <div className="p-3 text-center font-semibold text-slate-300 border-b border-slate-700">
                Yes
              </div>
              <div className="p-3 text-center font-semibold text-slate-300 border-r border-slate-700">
                Yes
              </div>
              <div className="p-4 rounded-lg bg-green-500/10 border border-green-500/50 text-center">
                <div className="font-semibold text-green-400">Success (OK)</div>
                <div className="text-xs text-slate-400 mt-1">Compilation proceeds</div>
              </div>
              <div className="p-3 text-center font-semibold text-slate-300 border-r border-slate-700">
                No
              </div>
              <div className="p-4 rounded-lg bg-red-500/10 border border-red-500/50 text-center">
                <div className="font-semibold text-red-400">Error (FAIL)</div>
                <div className="text-xs text-slate-400 mt-1">Compilation blocked</div>
              </div>
            </div>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardHeader>
            <CardTitle className="text-cyan-400">Trust Levels</CardTitle>
          </CardHeader>
          <CardContent>
            <div className="space-y-2">
              {[
                { level: 0, name: 'Unverified', desc: 'Development only', color: 'text-red-400' },
                { level: 1, name: 'Basic', desc: 'Internal tools', color: 'text-orange-400' },
                { level: 2, name: 'Standard', desc: 'General applications', color: 'text-yellow-400' },
                { level: 3, name: 'Enhanced', desc: 'Production systems', color: 'text-cyan-400' },
                { level: 4, name: 'Cryptographic', desc: 'Safety-critical', color: 'text-green-400' },
              ].map((trust) => (
                <div 
                  key={trust.level}
                  className="flex items-center gap-3 p-2 rounded-lg bg-slate-800/50"
                >
                  <div className="w-8 h-8 rounded-full bg-slate-700 flex items-center justify-center font-mono text-sm">
                    {trust.level}
                  </div>
                  <div className="flex-1">
                    <div className={`font-medium ${trust.color}`}>{trust.name}</div>
                    <div className="text-xs text-slate-500">{trust.desc}</div>
                  </div>
                  {trust.level >= 3 && (
                    <Lock className="w-4 h-4 text-slate-500" />
                  )}
                </div>
              ))}
            </div>
          </CardContent>
        </Card>
      </div>

      {/* Policy Categories */}
      <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-3">
              <FileCheck className="w-5 h-5 text-green-400" />
              <h3 className="font-semibold text-slate-200">Memory Policies</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Alignment validation</li>
              <li>• Ownership tracking</li>
              <li>• Use-after-free detection</li>
              <li>• Buffer overflow protection</li>
            </ul>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-3">
              <Eye className="w-5 h-5 text-cyan-400" />
              <h3 className="font-semibold text-slate-200">Type Policies</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Static type checking</li>
              <li>• Inference validation</li>
              <li>• Cast safety</li>
              <li>• Semantic consistency</li>
            </ul>
          </CardContent>
        </Card>

        <Card className="bg-slate-900/50 border-slate-800">
          <CardContent className="p-4">
            <div className="flex items-center gap-2 mb-3">
              <Lock className="w-5 h-5 text-purple-400" />
              <h3 className="font-semibold text-slate-200">Security Policies</h3>
            </div>
            <ul className="text-sm text-slate-400 space-y-1">
              <li>• Cryptographic attestation</li>
              <li>• Semantic fingerprinting</li>
              <li>• Zero-trust validation</li>
              <li>• Audit trail logging</li>
            </ul>
          </CardContent>
        </Card>
      </div>
    </div>
  );
}
