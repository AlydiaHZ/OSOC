package selector

object selectorElaborate extends App {
  val firtoolOptions = Array(
    "--lowering-options=" + List(
      "disallowLocalVariables",
      "disallowPackedArrays",
      "locationInfoStyle=wrapInAtSquareBracket"
    ).reduce(_ + "," + _),
    "--disable-all-randomization",
    "--strip-debug-info",
    "--split-verilog",
    "-o",
    "../npc/vsrc/selector",
  )
  circt.stage.ChiselStage.emitSystemVerilogFile(new top(), args, firtoolOptions)
}
