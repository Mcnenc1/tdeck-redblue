// M1 feasibility probe: does the MeshCore library compile inside our project?
#include <Mesh.h>
// Reference core MeshCore types so the linker/compiler must pull them in.
size_t mc_probe_packet_size() { return sizeof(mesh::Packet); }
