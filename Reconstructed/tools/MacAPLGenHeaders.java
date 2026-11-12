// Export the MacAPL data types, globals and prototypes as C for Reconstructed/ (run from Ghidra;
// then tools/make_headers.py builds include/ and check/ from tools/gen/).
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;
public class MacAPLGenHeaders extends GhidraScript {
 String cn(DataType d, String v) {
  if (d instanceof Pointer) { DataType t=((Pointer)d).getDataType(); if (t==null) return "void *"+v;
    if (t instanceof FunctionDefinition) return cn(t,"(*"+v+")");
    if (t instanceof Array) return cn(t,"(*"+v+")"); return cn(t,"*"+v); }
  if (d instanceof Array) { Array a=(Array)d; return cn(a.getDataType(), v+"["+a.getNumElements()+"]"); }
  if (d instanceof FunctionDefinition && v.startsWith("(")) { FunctionDefinition f=(FunctionDefinition)d; StringBuilder s=new StringBuilder();
    ParameterDefinition[] p=f.getArguments(); for (int i=0;i<p.length;i++){ if(i>0)s.append(", "); s.append(cn(p[i].getDataType(),p[i].getName())); } if(p.length==0)s.append("void");
    return cn(f.getReturnType(),v+"("+s+")"); }
  String n=base(d); return v.isEmpty()?n:n+" "+v; }
 String base(DataType d){ String n=d.getName();
  if (d instanceof ghidra.program.model.data.Enum || d instanceof Composite || d instanceof TypeDef || d instanceof FunctionDefinition) {
    if (d instanceof Composite && d.getCategoryPath().toString().equals("/MacAPL")) return (d instanceof Union?"union ":"struct ")+n; return n; }
  switch(n){case "undefined": case "undefined1": case "byte": case "uchar": return "unsigned char"; case "undefined2": case "ushort": case "word": return "unsigned short";
   case "undefined4": case "uint": case "dword": return "unsigned long"; case "int": return "long"; case "bool": return "Boolean"; case "pointer": return "void *"; case "void": return "void"; case "char": return "char"; case "short": return "short"; case "sbyte": return "signed char"; case "longlong": return "long long"; case "float": return "float"; case "double": return "double";
   case "undefined8": return "unsigned long long";}
  return n; }
 void order(DataType d, List<DataType> out, Set<String> done){ if (done.contains(d.getName())) return; done.add(d.getName());
   for (DataTypeComponent m: ((Composite)d).getDefinedComponents()) { DataType t=m.getDataType(); while (t instanceof Array) t=((Array)t).getDataType(); while (t instanceof TypeDef && !(((TypeDef)t).getDataType() instanceof Pointer)) t=((TypeDef)t).getDataType();
     if (t instanceof Composite && t.getCategoryPath().toString().equals("/MacAPL")) order(t,out,done); }
   out.add(d); }
 public void run() throws Exception {
  String dir="/Users/sarnau/Downloads/MacAPL/Reconstructed/tools/gen/"; new File(dir).mkdirs();
  DataTypeManager dtm=currentProgram.getDataTypeManager(); Category c=dtm.getCategory(new CategoryPath("/MacAPL"));
  List<DataType> all=new ArrayList<>(Arrays.asList(c.getDataTypes()));
  PrintWriter w=new PrintWriter(dir+"gen_types.h"); PrintWriter as=new PrintWriter(dir+"gen_asserts.h");
  // enums
  for (DataType d: all) if (d instanceof ghidra.program.model.data.Enum && d.getName().equals("TokenCode")) w.println("typedef long TokenCode;  /* a TokenByte widened to 32 bits (register copies); same values */\n");
  for (DataType d: all) if (d instanceof ghidra.program.model.data.Enum && !d.getName().equals("TokenCode")) { ghidra.program.model.data.Enum e=(ghidra.program.model.data.Enum)d;
    if (e.getDescription()!=null&&!e.getDescription().isEmpty()) w.println("/* "+e.getDescription()+" */");
    w.println("enum {"); long[] vs=e.getValues(); Arrays.sort(vs); String[] names=e.getNames();
    List<String> ns=new ArrayList<>(Arrays.asList(names)); ns.sort(Comparator.comparingLong(e::getValue));
    for (String nm: ns){ String cm=e.getComment(nm); w.println("    "+nm+" = "+e.getValue(nm)+","+(cm!=null&&!cm.isEmpty()?"  /* "+cm+" */":"")); }
    w.println("};"); String t=e.getLength()==1?"UInt8":e.getLength()==2?"SInt16":"long"; if (d.getName().equals("APLError")) t="short";
    w.println("typedef "+(e.getLength()==4?"long":t)+" "+d.getName()+";\n"); }
  // forward decls
  for (DataType d: all) if (d instanceof Structure||d instanceof Union) w.println("typedef "+(d instanceof Union?"union ":"struct ")+d.getName()+" "+d.getName()+";");
  w.println();
  List<DataType> tds=new ArrayList<>(); for (DataType d: all) if (d instanceof TypeDef) tds.add(d);
  tds.sort(Comparator.comparingInt(d -> { DataType t=((TypeDef)d).getDataType(); int k=0; while (t instanceof Pointer) t=((Pointer)t).getDataType(); return (t instanceof FunctionDefinition)?2:(t instanceof TypeDef)?1:0; }));
  for (DataType d: tds) w.println("typedef "+cn(((TypeDef)d).getDataType(),d.getName())+";");
  for (DataType d: all) if (d instanceof FunctionDefinition) w.println("typedef "+cn(d,"("+d.getName()+")").replace("("+d.getName()+")",d.getName())+";");
  w.println();
  List<DataType> comps=new ArrayList<>(); Set<String> done=new HashSet<>();
  for (DataType d: all) if (d instanceof Composite) order(d,comps,done);
  for (DataType d: comps) { Composite s=(Composite)d;
    w.println((d instanceof Union?"union ":"struct ")+d.getName()+" {"+(d.getDescription()!=null&&!d.getDescription().isEmpty()?"  /* "+d.getDescription()+" */":""));
    int pad=0;
    int at=0;
    for (DataTypeComponent m: s.getDefinedComponents()) { String fn=m.getFieldName(); if (fn==null) fn="field_0x"+Integer.toHexString(m.getOffset());
      if (d instanceof Structure && m.getOffset()>at) w.println("    unsigned char pad_"+Integer.toHexString(at).toUpperCase()+"["+(m.getOffset()-at)+"];  /* +$"+Integer.toHexString(at).toUpperCase()+" not used by the code */");
      at=Math.max(at,m.getOffset()+m.getLength());
      String cm=m.getComment(); w.println("    "+cn(m.getDataType(),fn)+";"+"  /* +$"+Integer.toHexString(m.getOffset()).toUpperCase()+(cm!=null&&!cm.isEmpty()?" "+cm:"")+" */");
      if (d instanceof Structure) as.println("_Static_assert(offsetof(struct "+d.getName()+", "+fn+") == 0x"+Integer.toHexString(m.getOffset())+", \""+d.getName()+"."+fn+"\");"); }
    if (d instanceof Structure && d.getLength()>at && !(s.getNumComponents()>0 && s.getComponent(s.getNumComponents()-1).getDataType() instanceof Array && ((Array)s.getComponent(s.getNumComponents()-1).getDataType()).getNumElements()<=1)) w.println("    unsigned char pad_"+Integer.toHexString(at).toUpperCase()+"["+(d.getLength()-at)+"];");
    w.println("};  /* $"+Integer.toHexString(d.getLength()).toUpperCase()+" bytes */\n");
    as.println("_Static_assert(sizeof("+(d instanceof Union?"union ":"struct ")+d.getName()+") == "+d.getLength()+", \""+d.getName()+"\");"); }
  w.close(); as.close();
  // globals
  PrintWriter g=new PrintWriter(dir+"gen_globals.h"); PrintWriter gt=new PrintWriter(dir+"gen_globals.tsv");
  SymbolIterator it=currentProgram.getSymbolTable().getAllSymbols(true);
  while (it.hasNext()) { Symbol s=it.next(); long a=s.getAddress().getOffset(); if (!s.isPrimary()||s.getSymbolType()!=SymbolType.LABEL||s.getSource()==SourceType.DEFAULT) continue;  // DAT_ labels: unnamed
   Data dd=getDataAt(s.getAddress()); String cm=currentProgram.getListing().getComment(CodeUnit.EOL_COMMENT,s.getAddress());
   String ty=dd==null?"unsigned char":cn(dd.getDataType(),"");
   if (s.getName().contains(".")||s.getName().contains("+")||s.getName().contains("[")) continue;
   if (a>=0x7FED44L&&a<0x800000L) gt.println(Long.toHexString(a)+"\t"+s.getName()+"\t"+(dd==null?"unsigned char "+s.getName():cn(dd.getDataType(),s.getName()))+"\t"+(dd==null?1:dd.getLength())+"\t"+(cm==null?"":cm.replace('\n',' ').replace('\t',' ')));
   if (a>=0x7FED44L&&a<0x800000L) g.println("extern "+(dd==null?"unsigned char "+s.getName():cn(dd.getDataType(),s.getName()))+";  /* A5-$"+Long.toHexString(0x800000L-a).toUpperCase()+(cm!=null?" "+cm.replace('\n',' '):"")+" */");
   else if (a<0x3000L) g.println("/* low memory $"+Long.toHexString(a).toUpperCase()+" "+s.getName()+" : "+ty+(cm!=null?" - "+cm.replace('\n',' '):"")+" */"); }
  g.close(); gt.close();
  // prototypes
  PrintWriter p=new PrintWriter(dir+"gen_protos.tsv");
  for (Function f: currentProgram.getFunctionManager().getFunctions(true)) { MemoryBlock b=currentProgram.getMemory().getBlock(f.getEntryPoint()); if (b==null||!b.getName().startsWith("CODE")) continue;
    StringBuilder s=new StringBuilder(); Parameter[] ps=f.getParameters(); for (int i=0;i<ps.length;i++){ if(i>0)s.append(", "); s.append(cn(ps[i].getDataType(),ps[i].getName())); } if(ps.length==0)s.append("void");
    String cm=f.getComment(); p.println(b.getName()+"\t"+f.getEntryPoint()+"\t"+f.getName()+"\t"+cn(f.getReturnType(),f.getName()+"("+s+")")+"\t"+f.getBody().getNumAddresses()+"\t"+(cm==null?"":cm.split("\n")[0])); }
  p.close(); println("ok");
 }}
