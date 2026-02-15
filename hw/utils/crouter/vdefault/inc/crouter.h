/*
 * crouter.h
 *
 *      Author: Sarmad Dahir
 *
 *      N target sockets -> K initiator sockets.
 */

#ifndef INC_CROUTER_H_
#define INC_CROUTER_H_

#include <crouter_types.h>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <cci_configuration>

using namespace cci;

template<int NUM_TARGETS, int NUM_INITIATORS>
class crouter: public sc_core::sc_module {
    public:
	tlm_utils::simple_target_socket_tagged<crouter>* inputs[NUM_TARGETS];
	tlm_utils::simple_initiator_socket_tagged<crouter>* outputs[NUM_INITIATORS];

    crouter(const sc_core::sc_module_name);
    ~crouter();

    private:
    cci_param<bool, CCI_IMMUTABLE_PARAM> silent;
    unsigned int decode_address(unsigned int);
    unsigned int remove_offset_from(unsigned int);
    void b_transport(int, tlm::tlm_generic_payload&, sc_core::sc_time&);
    unsigned int transport_dbg(int, tlm::tlm_generic_payload&);
};

#endif /* INC_CROUTER_H_ */
