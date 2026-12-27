#!/usr/bin/env ruby
# Check that the public one-argument contract and Executor trap ABI coexist.
require 'yaml'
entries = YAML.load_file(File.expand_path('../defs/ProcessMgr.yaml', __dir__))
public_entry = entries.find { |e| e['not-for'] == 'Executor' && e.dig('function', 'name') == 'GetFrontProcess' }
public_function = public_entry.fetch('function')
raise 'wrong public result' unless public_function['return'] == 'OSErr'
raise 'wrong public arguments' unless public_function['args'].map { |a| a['type'] } == ['ProcessSerialNumber*']
raise 'missing fixed ABI argument' unless public_function['body'].include?('__MultiversalGetFrontProcess68K(serial_number, -1)')
executor_entry = entries.find { |e| e['only-for'] == 'Executor' && e.dig('function', 'name') == 'GetFrontProcess' }
executor_function = executor_entry.fetch('function')
raise 'wrong Executor arguments' unless executor_function['args'].map { |a| a['type'] } == ['ProcessSerialNumber*', 'int32_t']
helper = entries.find { |e| e.dig('function', 'name') == '__MultiversalGetFrontProcess68K' }
raise 'internal helper leaked into Executor' unless helper['not-for'] == 'Executor'
raise 'wrong dispatcher' unless helper['function']['dispatcher'] == executor_function['dispatcher']
raise 'wrong selector' unless helper['function']['selector'] == executor_function['selector']
puts 'process_front: PASS'
