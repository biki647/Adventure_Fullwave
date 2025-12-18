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

##antenna
advcad antenna.gm3d antenna.pch ${MESH_SIZE}

chpch antenna.pch antenna.pcc

rm antenna.ptn

ln -s MESH.ptn antenna.ptn

advtmesh9m antenna

msh2pch antenna.msh 3

##assembly
mrpach air_3.pch air_3.pcg antenna_3.pch antenna_3.pcg -o monopole.pcm -g monopole.pcg

advtmesh9p monopole

advtmesh9m monopolec

advtmesh9s monopolec

msh2pch monopolecs.msh 3

#msh2pcm monopolecs.msh

adv_makefem monopolecs.msh monopolecs_3.fgr monopole.cnd monopole.dat MODEL/model_one/input.adv -memlimit 0

