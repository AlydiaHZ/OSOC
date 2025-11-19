package projectn.simpleALU

object simpleALUElaborate extends App {
  val firtoolOptions = Array(
    "--lowering-options=" + List(
      "disallowLocalVariables",
      "disallowPackedArrays",
      "locationInfoStyle=wrapInAtSquareBracket"
    ).reduce(_ + "," + _),
    "--disable-all-randomization",
    "--split-verilog",
    "-o",
    "../npc/vsrc/projectn/projectn/simpleALU",
    "--strip-debug-info",
    "-lower-memories"
  )
  circt.stage.ChiselStage.emitSystemVerilogFile(new top(), args, firtoolOptions)
}
