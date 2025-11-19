package projectn.encoder

object encoderElaborate extends App {
  val firtoolOptions = Array(
    "--lowering-options=" + List(
      "disallowLocalVariables",
      "disallowPackedArrays",
      "locationInfoStyle=wrapInAtSquareBracket"
    ).reduce(_ + "," + _),
    "--disable-all-randomization",
    "--split-verilog",
    "-o",
    "../npc/vsrc/projectn/encoder",
    "--strip-debug-info",
    "-lower-memories"
  )
  circt.stage.ChiselStage.emitSystemVerilogFile(new top(), args, firtoolOptions)
}
