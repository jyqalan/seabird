# Copies the version number and date of the SeaBird program into the R library.
# Run from the R-libraries folder. If the program or its version cannot be
# found, the library keeps the version it already has.

programs <- c("../bin/seabird.exe", "../bin/seabird", "../src/SeaBird.exe")
program <- programs[file.exists(programs)][1]

version <- NA
if (!is.na(program)) {
  output <- system2(normalizePath(program), "-h", stdout = TRUE, stderr = FALSE)
  version <- sub(" .*", "", grep("^v[0-9]", output, value = TRUE)[1])
}

pattern <- "^v([0-9.]+)-([0-9]{4}-[0-9]{2}-[0-9]{2})$"
if (grepl(pattern, version)) {
  description <- readLines("SeaBird/DESCRIPTION")
  description <- sub("^Version:.*", paste("Version:", sub(pattern, "\\1", version)), description)
  description <- sub("^Date:.*", paste("Date:", sub(pattern, "\\2", version)), description)
  writeLines(description, "SeaBird/DESCRIPTION")

  writeLines(c('"SeaBird.binary.version"<-', "function() {", paste0('return("', version, '")'), "}"),
             "SeaBird/R/SeaBird.binary.version.R")
  cat("SeaBird version", version, "from", program, "\n")
} else {
  cat("SeaBird version not found, so the library keeps its current version\n")
}
