#!/usr/bin/env ruby
# Exercise generated error paths with an original host connector double.
require 'set'
require 'tmpdir'
require_relative '../cincludes'

generator = CIncludesGenerator.new
generator.instance_variable_get(:@type_size_map)['OSStatus'] = 4
generator.instance_variable_get(:@type_size_map)['OSAError'] = 4
generator.instance_variable_get(:@type_size_map)['ComponentResult'] = 4
generator.instance_variable_get(:@type_size_map)['OSErr'] = 2
wrappers = ''
%w[OSStatus OSErr OSAError ComponentResult].each do |result|
  generator.generate_cfm_wrapper(out: wrappers,
    fun: { 'return' => result, 'cfm' => 'ExampleLibrary' },
    name: "Example#{result}", args: [])
end
raise 'missing error propagation' unless wrappers.scan('if(err) return err;').size == 4
# Keep the existing fallback policy for non-status return types.
{ 'Boolean' => 'if(err) return false;', nil => 'if(err) return;',
  'uint32_t' => 'if(err) return 0;', 'int32_t' => 'if(err) return 0;' }.each do |result, expected|
  generator.instance_variable_get(:@type_size_map)['Boolean'] = 1
  output = ''
  generator.generate_cfm_wrapper(out: output,
    fun: { 'return' => result, 'cfm' => 'ExampleLibrary' }, name: 'Fallback', args: [])
  raise 'changed non-status fallback' unless output.include?(expected)
end
# Host C does not have Macintosh Pascal strings or its calling convention.
# Only normalize those spellings; the generated control flow runs unchanged.
wrappers = wrappers.sub('#include "cfmwrapper.h"', '').gsub('\\p', '').gsub('pascal ', '')
source = <<~C
  #include <stdint.h>
  typedef int16_t OSErr;
  typedef int32_t OSStatus;
  typedef int32_t OSAError;
  typedef int32_t ComponentResult;
  typedef struct { void (*proc)(void); } __cfmsym;
  static OSErr connector_error;
  static int connects, disconnects, calls;
  static OSStatus status_call(void) { ++calls; return -123456; }
  static OSErr error_call(void) { ++calls; return -123; }
  static OSErr __cfmwrapper_connect(__cfmsym *symbol, const char *library,
      const char *name, unsigned procinfo) {
    (void)library; ++connects;
    if (connector_error) return connector_error;
    (void)name;
    symbol->proc = procinfo == 48
        ? (void (*)(void))status_call : (void (*)(void))error_call;
    return 0;
  }
  static void __cfmwrapper_disconnect(__cfmsym *symbol) { (void)symbol; ++disconnects; }
  #{wrappers}
  int main(void) {
    /* Both library and symbol lookup failures use this connector result. */
    connector_error = -2804;
    if (ExampleOSStatus() != -2804 || ExampleOSErr() != -2804 || ExampleOSAError() != -2804 || ExampleComponentResult() != -2804) return 1;
    connector_error = -2802;
    if (ExampleOSStatus() != -2802 || ExampleOSErr() != -2802 || ExampleOSAError() != -2802 || ExampleComponentResult() != -2802) return 2;
    if (disconnects || calls || connects != 8) return 3;
    connector_error = 0;
    if (ExampleOSStatus() != -123456 || ExampleOSErr() != -123 || ExampleOSAError() != -123456 || ExampleComponentResult() != -123456) return 4;
    if (disconnects != 4 || calls != 4 || connects != 12) return 5;
    return 0;
  }
C
Dir.mktmpdir('cfm-status') do |dir|
  path = File.join(dir, 'status.c')
  File.write(path, source)
  %w[c c++].each do |language|
    standard = language == 'c' ? 'c99' : 'c++11'
    %w[0 2].each do |opt|
      output = File.join(dir, "status-#{language}-#{opt}")
      raise 'compile failed' unless system(ENV.fetch('CC', 'cc'), '-x', language,
        "-std=#{standard}", "-O#{opt}", '-Wall', '-Wextra', '-Werror', path, '-o', output)
      raise 'generated status path failed' unless system(output)
    end
  end
end
puts 'cfm_status: PASS (C99/C++11, O0/O2, connector failure and success)'
