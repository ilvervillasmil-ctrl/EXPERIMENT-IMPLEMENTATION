// Emscripten forwards all four i64 arguments unchanged to the Rust instance.
addToLibrary({
  core_pinza_segmento: function(pending, observed, elapsed, interval) {
    return self.corePinza(pending, observed, elapsed, interval);
  }
});
