\name{write.sbd.file}
\alias{write.sbd.file}
\title{Writes an R object (created with 'extract.sbd.file') out to an external file, in a form suitable for use as a 'sbd' input parameter file for SEABIRD (i.e., population.sbd, estimation.sbd, or output.sbd}

\description{
Creates an external text file, with commands and sub-commands as for a SEABIRD input parameter file (i.e., population.sbd, estimation.sbd, or output.sbd from an R object created with 'extract.sbd.file'
}
\usage{
write.sbd.file(object,file,path)
}
\arguments{
  \item{object}{An R object containing a list of the SEABIRD commands and subcommands (see \link{extract.sbd.file})}
  \item{file}{character string giving the file name of the output file.}
  \item{path}{Optional character string giving the path to 'file'.}
}
\value{
  Invisible.
}
\note{
Illegal names can be used to name commands or subcommands in SEABIRD. Such names are converted to legal names by enclosing the string in quotes. The exact format of the object on the file is subject to change. No error checking is undertaken to ensure that the data in the R object accurately represents the data in the SEABIRD file. Note also that exact equality of read-in numeric data is machine specific.
}
\seealso{
\code{\link{SeaBird-package}}
}
