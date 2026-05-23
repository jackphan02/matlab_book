/*
* MATLAB Compiler: 4.14 (R2010b)
* Date: Wed Nov 10 23:14:04 2010
* Arguments: "-B" "macro_default" "-W" "dotnet:FFTNameSpace,FFT,3.5,private" "-T"
* "link:lib" "-d"
* "C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\FFTNameSpace\src" "-w"
* "enable:specified_file_mismatch" "-w" "enable:repeated_file" "-w"
* "enable:switch_ignored" "-w" "enable:missing_lib_sentinel" "-w" "enable:demo_license"
* "-v"
* "class{FFT:C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myfft.m,C:\Users\Own
* er\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myfft2.m,C:\Users\Owner\Documents\MATLAB\Ma
* tlabCppEngs\MFiles\FFT\myifft.m,C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT
* \myifft2.m}" 
*/
using System;
using System.Reflection;
using System.IO;
using MathWorks.MATLAB.NET.Arrays;
using MathWorks.MATLAB.NET.Utility;

#if SHARED
[assembly: System.Reflection.AssemblyKeyFile(@"")]
#endif

namespace FFTNameSpaceNative
{
  /// <summary>
  /// The FFT class provides a CLS compliant, Object (native) interface to the
  /// M-functions contained in the files:
  /// <newpara></newpara>
  /// C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myfft.m
  /// <newpara></newpara>
  /// C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myfft2.m
  /// <newpara></newpara>
  /// C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myifft.m
  /// <newpara></newpara>
  /// C:\Users\Owner\Documents\MATLAB\MatlabCppEngs\MFiles\FFT\myifft2.m
  /// <newpara></newpara>
  /// deployprint.m
  /// <newpara></newpara>
  /// printdlg.m
  /// </summary>
  /// <remarks>
  /// @Version 3.5
  /// </remarks>
  public class FFT : IDisposable
  {
    #region Constructors

    /// <summary internal= "true">
    /// The static constructor instantiates and initializes the MATLAB Compiler Runtime
    /// instance.
    /// </summary>
    static FFT()
    {
      if (MWMCR.MCRAppInitialized)
      {
        Assembly assembly= Assembly.GetExecutingAssembly();

        string ctfFilePath= assembly.Location;

        int lastDelimiter= ctfFilePath.LastIndexOf(@"\");

        ctfFilePath= ctfFilePath.Remove(lastDelimiter, (ctfFilePath.Length - lastDelimiter));

        string ctfFileName = "FFTNameSpace.ctf";

        Stream embeddedCtfStream = null;

        String[] resourceStrings = assembly.GetManifestResourceNames();

        foreach (String name in resourceStrings)
        {
          if (name.Contains(ctfFileName))
          {
            embeddedCtfStream = assembly.GetManifestResourceStream(name);
            break;
          }
        }
        mcr= new MWMCR("",
                       ctfFilePath, embeddedCtfStream, true);
      }
      else
      {
        throw new ApplicationException("MWArray assembly could not be initialized");
      }
    }


    /// <summary>
    /// Constructs a new instance of the FFT class.
    /// </summary>
    public FFT()
    {
    }


    #endregion Constructors

    #region Finalize

    /// <summary internal= "true">
    /// Class destructor called by the CLR garbage collector.
    /// </summary>
    ~FFT()
    {
      Dispose(false);
    }


    /// <summary>
    /// Frees the native resources associated with this object
    /// </summary>
    public void Dispose()
    {
      Dispose(true);

      GC.SuppressFinalize(this);
    }


    /// <summary internal= "true">
    /// Internal dispose function
    /// </summary>
    protected virtual void Dispose(bool disposing)
    {
      if (!disposed)
      {
        disposed= true;

        if (disposing)
        {
          // Free managed resources;
        }

        // Free native resources
      }
    }


    #endregion Finalize

    #region Methods

    /// <summary>
    /// Provides a single output, 0-input Objectinterface to the myfft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myfft()
    {
      return mcr.EvaluateFunction("myfft", new Object[]{});
    }


    /// <summary>
    /// Provides a single output, 1-input Objectinterface to the myfft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myfft(Object X)
    {
      return mcr.EvaluateFunction("myfft", X);
    }


    /// <summary>
    /// Provides the standard 0-input Object interface to the myfft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myfft(int numArgsOut)
    {
      return mcr.EvaluateFunction(numArgsOut, "myfft", new Object[]{});
    }


    /// <summary>
    /// Provides the standard 1-input Object interface to the myfft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myfft(int numArgsOut, Object X)
    {
      return mcr.EvaluateFunction(numArgsOut, "myfft", X);
    }


    /// <summary>
    /// Provides a single output, 0-input Objectinterface to the myfft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myfft2()
    {
      return mcr.EvaluateFunction("myfft2", new Object[]{});
    }


    /// <summary>
    /// Provides a single output, 1-input Objectinterface to the myfft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myfft2(Object X)
    {
      return mcr.EvaluateFunction("myfft2", X);
    }


    /// <summary>
    /// Provides the standard 0-input Object interface to the myfft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myfft2(int numArgsOut)
    {
      return mcr.EvaluateFunction(numArgsOut, "myfft2", new Object[]{});
    }


    /// <summary>
    /// Provides the standard 1-input Object interface to the myfft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myfft2(int numArgsOut, Object X)
    {
      return mcr.EvaluateFunction(numArgsOut, "myfft2", X);
    }


    /// <summary>
    /// Provides a single output, 0-input Objectinterface to the myifft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myifft()
    {
      return mcr.EvaluateFunction("myifft", new Object[]{});
    }


    /// <summary>
    /// Provides a single output, 1-input Objectinterface to the myifft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myifft(Object X)
    {
      return mcr.EvaluateFunction("myifft", X);
    }


    /// <summary>
    /// Provides the standard 0-input Object interface to the myifft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myifft(int numArgsOut)
    {
      return mcr.EvaluateFunction(numArgsOut, "myifft", new Object[]{});
    }


    /// <summary>
    /// Provides the standard 1-input Object interface to the myifft M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myifft(int numArgsOut, Object X)
    {
      return mcr.EvaluateFunction(numArgsOut, "myifft", X);
    }


    /// <summary>
    /// Provides a single output, 0-input Objectinterface to the myifft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myifft2()
    {
      return mcr.EvaluateFunction("myifft2", new Object[]{});
    }


    /// <summary>
    /// Provides a single output, 1-input Objectinterface to the myifft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Object containing the first output argument.</returns>
    ///
    public Object myifft2(Object X)
    {
      return mcr.EvaluateFunction("myifft2", X);
    }


    /// <summary>
    /// Provides the standard 0-input Object interface to the myifft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myifft2(int numArgsOut)
    {
      return mcr.EvaluateFunction(numArgsOut, "myifft2", new Object[]{});
    }


    /// <summary>
    /// Provides the standard 1-input Object interface to the myifft2 M-function.
    /// </summary>
    /// <remarks>
    /// </remarks>
    /// <param name="numArgsOut">The number of output arguments to return.</param>
    /// <param name="X">Input argument #1</param>
    /// <returns>An Array of length "numArgsOut" containing the output
    /// arguments.</returns>
    ///
    public Object[] myifft2(int numArgsOut, Object X)
    {
      return mcr.EvaluateFunction(numArgsOut, "myifft2", X);
    }


    /// <summary>
    /// This method will cause a MATLAB figure window to behave as a modal dialog box.
    /// The method will not return until all the figure windows associated with this
    /// component have been closed.
    /// </summary>
    /// <remarks>
    /// An application should only call this method when required to keep the
    /// MATLAB figure window from disappearing.  Other techniques, such as calling
    /// Console.ReadLine() from the application should be considered where
    /// possible.</remarks>
    ///
    public void WaitForFiguresToDie()
    {
      mcr.WaitForFiguresToDie();
    }



    #endregion Methods

    #region Class Members

    private static MWMCR mcr= null;

    private bool disposed= false;

    #endregion Class Members
  }
}
