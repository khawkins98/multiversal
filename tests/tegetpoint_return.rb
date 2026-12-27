#!/usr/bin/env ruby
# Generate both consumers: the public Toolbox API returns a Point, while
# Executor keeps its existing packed scalar implementation. No Apple SDK needed.
require 'tmpdir'
require 'rbconfig'

Dir.chdir(File.expand_path('..', __dir__)) do
  Dir.mktmpdir('tegetpoint-return') do |dir|
    %w[CIncludes Executor].each do |target|
      output = File.join(dir, target)
      abort "#{target} generation failed" unless system(RbConfig.ruby,
        'make-multiverse.rb', '-G', target, '-o', output)
    end
    header = File.read(File.join(dir, 'CIncludes/CIncludes/Multiverse.h'))
    abort 'Duplicate Toolbox prototype' unless header.scan(/pascal \w+ TEGetPoint\(/).length == 1
    abort 'Toolbox Point return missing' unless header.include?(
      'pascal Point TEGetPoint(INTEGER offset, TEHandle teh) M68K_INLINE(0x3F3C, 0x0008, 0xA83D);')
    executor = File.read(File.join(dir, 'Executor/api/TextEdit.h'))
    abort 'Executor scalar interface changed' unless executor.include?(
      'LONGINT C_TEGetPoint(INTEGER offset, TEHandle teh);')
    puts 'tegetpoint_return: PASS (generation; runtime not tested)'
  end
end
