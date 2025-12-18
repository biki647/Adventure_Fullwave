#!/bin/sh

MESH_SIZE=`tail -n 1 MESH.ptn`
echo #                                                                           
echo MESH_SIZE is ${MESH_SIZE}
echo #


##air
advcad air.gm3d air.pch ${MESH_SIZE}

chpch air.pch air.pcc

rm air.ptn

ln -s MESH.ptn air.ptn

advtmesh9m air

msh2pch air.msh 3

##anttena7
advcad antenna.gm3d antenna.pch ${MESH_SIZE}

chpch antenna.pch antenna.pcc

rm antenna.ptn

ln -s MESH.ptn antenna.ptn

advtmesh9m antenna

msh2pch antenna.msh 3

##assembly
mrpach air_3.pch air_3.pcg antenna_3.pch antenna_3.pcg -o dipole.pcm -g dipole.pcg

advtmesh9p dipole

advtmesh9m dipolec

adv_makepml dipolec.msh dipolecpml.msh 8 0.03 0.03 0.03 0.03 0.03 0.03 0.03 0.03

advtmesh9s dipolecpml

msh2pch dipolecpmls.msh 3

#msh2pcm dipolecs.msh

adv_makefem dipolecpmls.msh dipolecpmls_3.fgr dipole.cnd dipole.dat MODEL/model_one/input.adv -memlimit 0
