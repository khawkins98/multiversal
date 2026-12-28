#!/usr/bin/env ruby
# Original host test of generated lvalue and setter evaluation semantics.
require 'set'
require 'tmpdir'
require_relative '../cincludes'

def hexlit(value, width = 16)
  '0x' + value.to_s(16).upcase.rjust(width / 4, '0')
end
generator = CIncludesGenerator.new
output = ''
generator.instance_variable_set(:@out, output)
generator.declare_lowmem('name' => 'CarrierFixture', 'type' => 'Color',
  'address' => 3488, 'volatile-address' => true)
raise 'missing volatile pointer carrier' unless output.include?('Color * volatile address')
# Relocate this original fixture to owned host memory; never touch host low memory.
output = output.gsub('(Color *)0x0DA0', '&storage')
source = <<~C
  typedef struct { unsigned short red, green, blue; } Color;
  static Color storage;
  static int evaluations;
  static Color next_color(void) { Color c = { 12, 34, 56 }; ++evaluations; return c; }
  #{output}
  int main(void) {
    Color copy;
    if (&LMGetCarrierFixture() != &storage) return 1;
    LMSetCarrierFixture(next_color());
    if (evaluations != 1) return 2;
    copy = LMGetCarrierFixture();
    if (copy.red != 12 || copy.green != 34 || copy.blue != 56) return 3;
    LMGetCarrierFixture().green = 78;
    if (storage.green != 78) return 4;
    return 0;
  }
C
# Unmarked entries keep the exact existing macro implementation.
plain = ''
generator.instance_variable_set(:@out, plain)
generator.declare_lowmem('name' => 'PlainFixture', 'type' => 'int16_t', 'address' => 3488)
raise 'changed unmarked getter' unless plain.include?('#define LMGetPlainFixture() (*(int16_t*)0x0DA0)')
raise 'changed unmarked setter' unless plain.include?('#define LMSetPlainFixture(val) (*(int16_t*)0x0DA0 = val)')
Dir.mktmpdir('lowmem-carrier') do |dir|
  path = File.join(dir, 'fixture.c')
  File.write(path, source)
  %w[c c++].each do |language|
    standard = language == 'c' ? 'c99' : 'c++11'
    %w[0 2].each do |opt|
      output = File.join(dir, "fixture-#{language}-#{opt}")
      raise 'compile failed' unless system(ENV.fetch('CC', 'cc'), '-x', language,
        "-std=#{standard}", "-O#{opt}", '-Wall', '-Wextra', '-Warray-bounds', '-Werror', path, '-o', output)
      raise 'lvalue semantics failed' unless system(output)
    end
  end
end
puts 'lowmem_carrier: PASS (C99/C++11 O0/O2, owned storage, lvalue/address, setter evaluation, unchanged scalar)'
