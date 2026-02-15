################################################################################
# Project setup: needs to be sourced 
################################################################################
###      _
###    c a d e n c e
###
### Project name : AutoSoC VP
### Project admin: ernesto
### Creation date: 21/10/2023
###
# -------------------------------------------------------------------------------------
# Local catalog
# -------------------------------------------------------------------------------------
# Set PROJECT_NAME
setenv PROJECT_NAME Autosoc_VP

echo "AutoSoC VP Project Setup"
set source = ($_)

if ( "x$source" == "x") then
  setenv project_root `pwd`
else
  set project_root = `readlink -f $source[2]`
  set project_root = `dirname $project_root`
  set project_root = `dirname $project_root`
endif

setenv PROJECT_ROOT	$project_root

echo "PROJECT_ROOT    : $PROJECT_ROOT"
echo "PROJECT_NAME    : $PROJECT_NAME"

# Enable group sharing
umask 007

# Module loading
setenv MODULEPATH $PROJECT_ROOT/etc/modules/\:$MODULEPATH

module purge

foreach line ( "`cat $project_root/etc/module.list`" )
  module load $line
end

# Set LM_LICENSE_FILE
setenv LM_LICENSE_FILE 27000@10.209.176.141:$LM_LICENSE_FILE

# Add catalog bin to path
setenv LD_LIBRARY_PATH $PROJECT_ROOT/dep\:$LD_LIBRARY_PATH

# Set aliases
source $PROJECT_ROOT/etc/aliases.sh
