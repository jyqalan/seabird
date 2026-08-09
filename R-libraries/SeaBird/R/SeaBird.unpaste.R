# $Id: SeaBird.unpaste.R 1747 2007-11-12 21:01:38Z adunn $
"SeaBird.unpaste"<-
function(string, sep)
{
# FD change " " to sep
  if(SeaBird.inR()) {
    return(unlist(strsplit(string, sep)))
  }
  if(SeaBird.inS()) {
# this code written by Ralph Coburn
    write(string, "unpaste.temp.output")
    scan("unpaste.temp.output", w = "")
  }
  else {
# in S+
    unlist(unpaste(string, sep))
  }
}
