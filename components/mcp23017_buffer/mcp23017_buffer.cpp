#include "mcp23017_buffer.h"
#include "esphome/core/log.h"

namespace esphome {
namespace mcp23017_buffer {

static const char *const TAG = "mcp23017_buffer";

void MCP23017_buffer::setup() {
  ESP_LOGCONFIG(TAG, "Setting up MCP23017 BUFFER...");
  uint8_t iocon;
  if (!this->read_reg(mcp23x17_base::MCP23X17_IOCONA, &iocon)) {
    this->mark_failed();
    return;
  }

  // Read current output register state
  this->read_reg(mcp23x17_base::MCP23X17_OLATA, &this->olat_a_);
  this->read_reg(mcp23x17_base::MCP23X17_OLATB, &this->olat_b_);

  if (this->open_drain_ints_) {
    // enable open-drain interrupt pins, 3.3V-safe
    this->write_reg(mcp23x17_base::MCP23X17_IOCONA, 0x04);
    this->write_reg(mcp23x17_base::MCP23X17_IOCONB, 0x04);
  }

  // Abilita la cache nativa di ESPHome per questo expander.
  // Sostituisce i custom loop() e digital_read() affidando
  // il meccanismo di cache direttamente al core di ESPHome.
  this->set_invalidate_on_read_(false);
}

void MCP23017_buffer::dump_config() { ESP_LOGCONFIG(TAG, "MCP23017 buffer: "); }

bool MCP23017_buffer::read_reg(uint8_t reg, uint8_t *value) {
  if (this->is_failed())
    return false;

  return this->read_byte(reg, value);
}

bool MCP23017_buffer::write_reg(uint8_t reg, uint8_t value) {
  if (this->is_failed())
    return false;

  return this->write_byte(reg, value);
}

}  // namespace mcp23017_buffer
}  // namespace esphome
