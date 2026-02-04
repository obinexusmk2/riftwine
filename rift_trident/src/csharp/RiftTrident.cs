/**
 * @file RiftTrident.cs
 * @brief RIFT C# Bridge - .NET wrapper for Trident Consensus
 */

using System;
using System.Runtime.InteropServices;
using System.Collections.Generic;

namespace RiftTrident
{
    /* ========================================================================
     * Enums
     * ======================================================================== */
    public enum RiftPolarity : byte
    {
        Positive = (byte)'+',
        Negative = (byte)'-',
        Epsilon = (byte)'0',
        Unbound = (byte)'?'
    }

    public enum TridentPole
    {
        X = 0,  // Upload/Local
        Y = 1,  // Runtime
        Z = 2   // Backup/Remote
    }

    public enum TridentNodeRole
    {
        Local = 0,
        Runtime = 1,
        Remote = 2,
        Mirror = 3,
        Archive = 4
    }

    public enum SemVerState
    {
        Legacy = 0,
        Experimental = 1,
        Beta = 2,
        Stable = 3,
        Lts = 4
    }

    public enum ResolutionStrategy
    {
        Greedy = 0,
        Conservative = 1,
        Hybrid = 2,
        AStar = 3
    }

    public enum ResolutionStatus
    {
        Unbound = 0,
        Bound = 1,
        UnboundFault = 2,
        Resolving = 3,
        Resolved = 4,
        Conflict = 5
    }

    public enum ConsensusStatus
    {
        Unbound = 0,
        Bound = 1,
        Fault = 2,
        Pending = 3
    }

    /* ========================================================================
     * Structs
     * ======================================================================== */
    [StructLayout(LayoutKind.Sequential)]
    public struct RiftVersion
    {
        public uint Major;
        public SemVerState MajorState;
        public uint Minor;
        public SemVerState MinorState;
        public uint Patch;
        public SemVerState PatchState;
        public RiftPolarity Polarity;
        public uint Build;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct RiftCoordinate
    {
        public double X;
        public double Y;
        public double Z;
        public double Confidence;
        public RiftPolarity Polarity;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct ConsensusResult
    {
        public ConsensusStatus Status;
        public IntPtr Node;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 512)]
        public string Message;
        public double Confidence;
    }

    /* ========================================================================
     * Version Class
     * ======================================================================== */
    public class Version
    {
        public uint Major { get; set; }
        public SemVerState MajorState { get; set; }
        public uint Minor { get; set; }
        public SemVerState MinorState { get; set; }
        public uint Patch { get; set; }
        public SemVerState PatchState { get; set; }
        public RiftPolarity Polarity { get; set; }
        public uint Build { get; set; }

        public Version(uint major = 0, uint minor = 0, uint patch = 0)
        {
            Major = major;
            MajorState = SemVerState.Stable;
            Minor = minor;
            MinorState = SemVerState.Stable;
            Patch = patch;
            PatchState = SemVerState.Stable;
            Polarity = RiftPolarity.Positive;
            Build = 0;
        }

        public static Version Parse(string versionString)
        {
            var v = NativeMethods.RiftSemverParse(versionString);
            return FromNative(v);
        }

        public override string ToString()
        {
            var v = ToNative();
            IntPtr ptr = Marshal.AllocHGlobal(256);
            try
            {
                NativeMethods.RiftSemverTostring(v, ptr, 256);
                return Marshal.PtrToStringAnsi(ptr);
            }
            finally
            {
                Marshal.FreeHGlobal(ptr);
            }
        }

        public bool CompatibleWith(Version other)
        {
            return NativeMethods.RiftSemverCompatible(ToNative(), other.ToNative());
        }

        public int CompareTo(Version other)
        {
            return NativeMethods.RiftSemverCompare(ToNative(), other.ToNative());
        }

        internal RiftVersion ToNative()
        {
            return new RiftVersion
            {
                Major = Major,
                MajorState = MajorState,
                Minor = Minor,
                MinorState = MinorState,
                Patch = Patch,
                PatchState = PatchState,
                Polarity = Polarity,
                Build = Build
            };
        }

        internal static Version FromNative(RiftVersion v)
        {
            return new Version
            {
                Major = v.Major,
                MajorState = v.MajorState,
                Minor = v.Minor,
                MinorState = v.MinorState,
                Patch = v.Patch,
                PatchState = v.PatchState,
                Polarity = v.Polarity,
                Build = v.Build
            };
        }
    }

    /* ========================================================================
     * Coordinate Class
     * ======================================================================== */
    public class Coordinate
    {
        public double X { get; set; }
        public double Y { get; set; }
        public double Z { get; set; }
        public double Confidence { get; set; }
        public RiftPolarity Polarity { get; set; }

        public Coordinate(double x = 0.0, double y = 0.0, double z = 0.0)
        {
            X = x;
            Y = y;
            Z = z;
            Confidence = 1.0;
            Polarity = RiftPolarity.Positive;
        }

        public double DistanceTo(Coordinate other)
        {
            double dx = X - other.X;
            double dy = Y - other.Y;
            double dz = Z - other.Z;
            return Math.Sqrt(dx * dx + dy * dy + dz * dz);
        }

        internal RiftCoordinate ToNative()
        {
            return new RiftCoordinate
            {
                X = X,
                Y = Y,
                Z = Z,
                Confidence = Confidence,
                Polarity = Polarity
            };
        }

        internal static Coordinate FromNative(RiftCoordinate c)
        {
            return new Coordinate
            {
                X = c.X,
                Y = c.Y,
                Z = c.Z,
                Confidence = c.Confidence,
                Polarity = c.Polarity
            };
        }
    }

    /* ========================================================================
     * Node Class
     * ======================================================================== */
    public class Node : IDisposable
    {
        internal IntPtr CNode { get; private set; }
        private bool _disposed = false;

        internal Node(IntPtr cNode)
        {
            CNode = cNode;
        }

        public string Name
        {
            get
            {
                if (_disposed) throw new ObjectDisposedException("Node");
                // This would need a native getter function
                return "";
            }
        }

        public bool IsBound
        {
            get
            {
                if (_disposed) throw new ObjectDisposedException("Node");
                // This would need a native getter function
                return false;
            }
        }

        public RiftPolarity Polarity
        {
            get
            {
                if (_disposed) throw new ObjectDisposedException("Node");
                // This would need a native getter function
                return RiftPolarity.Epsilon;
            }
        }

        public double Confidence
        {
            get
            {
                if (_disposed) throw new ObjectDisposedException("Node");
                // This would need a native getter function
                return 0.0;
            }
        }

        public void SetVersion(Version version)
        {
            if (_disposed) throw new ObjectDisposedException("Node");
            // This would need a native setter function
        }

        public void SetCoordinate(Coordinate coord)
        {
            if (_disposed) throw new ObjectDisposedException("Node");
            // This would need a native setter function
        }

        public bool ConnectTo(Node target, int incomingSlot)
        {
            if (_disposed) throw new ObjectDisposedException("Node");
            if (target == null) throw new ArgumentNullException(nameof(target));
            return NativeMethods.TridentNodeConnect(CNode, target.CNode, incomingSlot);
        }

        public bool IsConsensusReady()
        {
            if (_disposed) throw new ObjectDisposedException("Node");
            return NativeMethods.TridentNodeIsConsensusReady(CNode);
        }

        public void Dispose()
        {
            if (!_disposed)
            {
                // Note: Nodes are owned by the graph, so we don't destroy them here
                _disposed = true;
            }
        }
    }

    /* ========================================================================
     * Graph Class
     * ======================================================================== */
    public class Graph : IDisposable
    {
        internal IntPtr CGraph { get; private set; }
        private Dictionary<string, Node> _nodes = new Dictionary<string, Node>();
        private bool _disposed = false;

        public Graph(ResolutionStrategy strategy = ResolutionStrategy.Hybrid)
        {
            CGraph = NativeMethods.TridentGraphCreate(strategy);
            if (CGraph == IntPtr.Zero)
            {
                throw new InvalidOperationException("Failed to create TridentGraph");
            }
        }

        public Node AddNode(string name, TridentNodeRole role, TridentPole pole)
        {
            if (_disposed) throw new ObjectDisposedException("Graph");
            if (string.IsNullOrEmpty(name)) throw new ArgumentException("Name cannot be null or empty", nameof(name));

            IntPtr nodePtr = NativeMethods.TridentGraphAdd(CGraph, name, role, pole);
            if (nodePtr == IntPtr.Zero)
            {
                throw new InvalidOperationException($"Failed to add node '{name}'");
            }

            var node = new Node(nodePtr);
            // Note: We'd need a native getter for the node ID to store it properly
            return node;
        }

        public Node FindNode(string id)
        {
            if (_disposed) throw new ObjectDisposedException("Graph");
            if (_nodes.TryGetValue(id, out Node node))
            {
                return node;
            }

            IntPtr nodePtr = NativeMethods.TridentGraphFind(CGraph, id);
            if (nodePtr == IntPtr.Zero)
            {
                return null;
            }

            node = new Node(nodePtr);
            _nodes[id] = node;
            return node;
        }

        public int Size
        {
            get
            {
                if (_disposed) throw new ObjectDisposedException("Graph");
                return (int)NativeMethods.TridentGraphSize(CGraph);
            }
        }

        public bool CheckThreePoleConsensus()
        {
            if (_disposed) throw new ObjectDisposedException("Graph");
            // This would need a native function
            return false;
        }

        public double GetOverallConfidence()
        {
            if (_disposed) throw new ObjectDisposedException("Graph");
            // This would need a native function
            return 0.0;
        }

        public void Dispose()
        {
            if (!_disposed)
            {
                if (CGraph != IntPtr.Zero)
                {
                    NativeMethods.TridentGraphDestroy(CGraph);
                    CGraph = IntPtr.Zero;
                }
                _disposed = true;
            }
        }
    }

    /* ========================================================================
     * Module Class (Dynamic Loading)
     * ======================================================================== */
    public class Module : IDisposable
    {
        internal IntPtr CModule { get; private set; }
        private bool _disposed = false;

        public static Module Load(string path)
        {
            IntPtr mod = NativeMethods.RiftModuleLoad(path);
            if (mod == IntPtr.Zero)
            {
                string error = Marshal.PtrToStringAnsi(NativeMethods.RiftModuleError());
                throw new DllNotFoundException($"Failed to load module '{path}': {error}");
            }
            return new Module(mod);
        }

        private Module(IntPtr cModule)
        {
            CModule = cModule;
        }

        public IntPtr GetSymbol(string name)
        {
            if (_disposed) throw new ObjectDisposedException("Module");
            IntPtr sym = NativeMethods.RiftModuleSymbol(CModule, name);
            if (sym == IntPtr.Zero)
            {
                string error = Marshal.PtrToStringAnsi(NativeMethods.RiftModuleError());
                throw new EntryPointNotFoundException($"Symbol '{name}' not found: {error}");
            }
            return sym;
        }

        public T GetFunction<T>(string name) where T : Delegate
        {
            IntPtr ptr = GetSymbol(name);
            return Marshal.GetDelegateForFunctionPointer<T>(ptr);
        }

        public bool IsLoaded
        {
            get
            {
                if (_disposed) return false;
                // This would need a native getter
                return true;
            }
        }

        public static string GetExtension()
        {
            IntPtr ptr = NativeMethods.RiftModuleExtension();
            return Marshal.PtrToStringAnsi(ptr);
        }

        public static string BuildPath(string name)
        {
            IntPtr buffer = Marshal.AllocHGlobal(512);
            try
            {
                NativeMethods.RiftModuleBuildPath(name, buffer, 512);
                return Marshal.PtrToStringAnsi(buffer);
            }
            finally
            {
                Marshal.FreeHGlobal(buffer);
            }
        }

        public void Dispose()
        {
            if (!_disposed)
            {
                if (CModule != IntPtr.Zero)
                {
                    NativeMethods.RiftModuleUnload(CModule);
                    CModule = IntPtr.Zero;
                }
                _disposed = true;
            }
        }
    }

    /* ========================================================================
     * Native Methods (P/Invoke)
     * ======================================================================== */
    internal static class NativeMethods
    {
        private const string DllName = "librift";

        // Version methods
        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern RiftVersion RiftSemverParse([MarshalAs(UnmanagedType.LPStr)] string versionString);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern int RiftSemverCompare(RiftVersion a, RiftVersion b);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftSemverTostring(RiftVersion version, IntPtr buffer, uint buflen);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool RiftSemverCompatible(RiftVersion a, RiftVersion b);

        // Graph methods
        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr TridentGraphCreate(ResolutionStrategy strategy);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern void TridentGraphDestroy(IntPtr graph);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr TridentGraphAdd(IntPtr graph, [MarshalAs(UnmanagedType.LPStr)] string name, 
            TridentNodeRole role, TridentPole pole);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr TridentGraphFind(IntPtr graph, [MarshalAs(UnmanagedType.LPStr)] string id);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern uint TridentGraphSize(IntPtr graph);

        // Node methods
        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool TridentNodeConnect(IntPtr from, IntPtr to, int incomingSlot);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool TridentNodeIsConsensusReady(IntPtr node);

        // Module methods
        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftModuleLoad([MarshalAs(UnmanagedType.LPStr)] string path);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        public static extern bool RiftModuleUnload(IntPtr module);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftModuleSymbol(IntPtr module, [MarshalAs(UnmanagedType.LPStr)] string symbolName);

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftModuleError();

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftModuleExtension();

        [DllImport(DllName, CallingConvention = CallingConvention.Cdecl)]
        public static extern IntPtr RiftModuleBuildPath([MarshalAs(UnmanagedType.LPStr)] string name, 
            IntPtr buffer, uint buflen);
    }

    /* ========================================================================
     * Example Usage
     * ========================================================================
     * 
     * class Program
     * {
     *     static void Main(string[] args)
     *     {
     *         // Create graph
     *         using (var graph = new Graph(ResolutionStrategy.Hybrid))
     *         {
     *             // Add nodes
     *             var xNode = graph.AddNode("local", TridentNodeRole.Local, TridentPole.X);
     *             var yNode = graph.AddNode("runtime", TridentNodeRole.Runtime, TridentPole.Y);
     *             var zNode = graph.AddNode("remote", TridentNodeRole.Remote, TridentPole.Z);
     *             
     *             // Connect nodes
     *             xNode.ConnectTo(yNode, 0);
     *             zNode.ConnectTo(yNode, 1);
     *             
     *             // Check consensus
     *             if (graph.CheckThreePoleConsensus())
     *             {
     *                 Console.WriteLine("Three-pole consensus achieved!");
     *             }
     *         }
     *     }
     * }
     */
}
