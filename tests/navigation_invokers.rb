#!/usr/bin/env ruby
# Generator contract checks without Apple headers or guest media.
require 'yaml'
require_relative '../cincludes'

def hexlit(value, width = 16)
  '0x' + value.to_s(16).upcase.rjust(width / 4, '0')
end

def emit(value)
  generator = CIncludesGenerator.new
  generator.instance_variable_set(:@out, '')
  generator.instance_variable_get(:@type_size_map).merge!(
    'Boolean' => 1, 'NavEventCallbackMessage' => 4, 'NavFilterModes' => 4)
  generator.declare_funptr(value)
  generator.instance_variable_get(:@out)
end

navigation = YAML.load_file(File.expand_path('../defs/Navigation.yaml', __dir__))
callbacks = navigation.map { |entry| entry['funptr'] }.compact
raise 'unexpected invocation scope' unless callbacks.size == 3
callbacks.each do |value|
  output = emit(value)
  helper = value.fetch('invoke')
  raise 'missing native or CFM helper' unless output.scan(/static __inline__ .* #{helper}\(/).size == 2
  carbon = output.split('#elif TARGET_RT_MAC_CFM').first
  raise 'Carbon changed' if carbon.include?(helper)
  without = value.reject { |key, _| key == 'invoke' }
  raise 'helper generated without opt-in' if emit(without).include?(helper)
end

['C', 'register'].each do |kind|
  value = { 'name' => 'ExampleUPP', 'invoke' => 'InvokeExampleUPP',
            'args' => [{ 'type' => 'uint32_t', 'name' => 'value' }] }
  kind == 'C' ? value['callconv'] = 'C' : value['args'][0]['register'] = 'D0'
  begin
    emit(value)
  rescue RuntimeError => error
    raise unless error.message.include?('invocation helper')
    next
  end
  raise "accepted unsupported #{kind} invocation helper"
end
puts 'navigation_invokers: PASS'
