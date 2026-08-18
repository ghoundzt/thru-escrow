/* thru-escrow - Thru Program
 * On-chain escrow & conditional token vault router
 */

#include <thru-sdk/c/tn_sdk.h>
#include <stdint.h>
#include <stddef.h>

/* Definisi Opcode Instruksi */
#define OP_PING     0x00  /* Contract check / Ping */
#define OP_DEPOSIT  0x01  /* Deposit & Lock funds */
#define OP_RELEASE  0x02  /* Release dana ke Penerima */
#define OP_REFUND   0x03  /* Refund dana ke Pengirim */

/* Definisi Return Status */
#define STATUS_OK              0UL
#define ERR_INVALID_PAYLOAD    1UL
#define ERR_UNKNOWN_OPCODE     2UL
#define ERR_INSUFFICIENT_LEN   3UL

TSDK_ENTRYPOINT_FN void
start( void const * instruction_data,
       ulong        instruction_data_sz ) {

  /* 1. Health check jika dipanggil tanpa payload data */
  if ( instruction_data == NULL || instruction_data_sz < 1UL ) {
    tsdk_return( STATUS_OK );
  }

  const uint8_t * payload = (const uint8_t *)instruction_data;
  uint8_t opcode = payload[0];

  /* 2. Routing logika berdasarkan opcode */
  switch ( opcode ) {
    case OP_PING:
      tsdk_return( STATUS_OK );
      break;

    case OP_DEPOSIT:
      /* Minimal payload: 1 byte opcode + 8 byte amount = 9 bytes */
      if ( instruction_data_sz < 9UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    case OP_RELEASE:
      /* Minimal payload: 1 byte opcode + 1 byte auth flag = 2 bytes */
      if ( instruction_data_sz < 2UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    case OP_REFUND:
      /* Minimal payload: 1 byte opcode + 1 byte reason code = 2 bytes */
      if ( instruction_data_sz < 2UL ) {
        tsdk_return( ERR_INSUFFICIENT_LEN );
      }
      tsdk_return( STATUS_OK );
      break;

    default:
      tsdk_return( ERR_UNKNOWN_OPCODE );
      break;
  }
}
